// Functions of Scaleform/gfx/GFx_Sprite in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14226c690  Scaleform/gfx/GFx_Sprite.cpp:1125
namespace ns_Scaleform_GFx_Sprite_GotoFrame {
namespace Scaleform {
namespace GFx {
class Sprite;
class MovieImpl {
public:
  struct Methods {
    void *earlier[48];
    void *(*GetHeap)(MovieImpl *);
  } *methods;
  char movieData[56];
  void *heap;
};
struct RootNode {
  char state[16];
  MovieImpl *pMovie;
};
struct AvmSprite {
  struct Methods {
    void *base[27];
    void (*onFrame)(AvmSprite *, unsigned);
  } *methods;
};
struct AvmObject {
  struct Methods {
    void *base[2];
    AvmSprite *(*sprite)(AvmObject *);
  } *methods;
};
struct DisplayList {
  void MarkAllEntriesForRemoval(Sprite *, unsigned);
  void UnloadMarkedObjects(Sprite *);
};
extern void Scaleform_GFx_DisplayList_MarkAllEntriesForRemoval(void *, void *, unsigned),
    Scaleform_GFx_DisplayList_UnloadMarkedObjects(void *, void *);
class TimelineSnapshot {
  void *first, *last;
  unsigned pageCount;
  void *freeList, *pageHeap;
  void *elements;
  size_t size, capacity;
  void *arrayHeap;
  struct Links {
    Links *prev, *next;
  } list;
  Sprite *pOwnerSprite;
  unsigned Direction;

public:
  TimelineSnapshot(Sprite *owner, void *heap, unsigned dir)
      : first(0), last(0), pageCount(50), freeList(0), pageHeap(heap),
        elements(0), size(0), capacity(0), arrayHeap(heap), pOwnerSprite(owner),
        Direction(dir) {
    list.next = list.prev = &list;
  }
  ~TimelineSnapshot();
  void MakeSnapshot(void *, unsigned, unsigned);
  void ExecuteSnapshot(Sprite *);
};
extern void Scaleform_GFx_TimelineSnapshot_MakeSnapshot(TimelineSnapshot *, void *, unsigned, unsigned),
    Scaleform_GFx_TimelineSnapshot_ExecuteSnapshot(TimelineSnapshot *, Sprite *);
class Sprite {
public:
  virtual ~Sprite();
  char base[24];
  RootNode *root;
  unsigned objectData;
  int Depth;
  char displayState[58];
  unsigned short Flags;
  unsigned char miscFlags, AvmObjOffset;
  char children[106];
  DisplayList mDisplayList;
  char containerData[55];
  void *pDef;
  unsigned PlayStatePriv, CurrentFrame;
  bool IsFlagSet(unsigned bit) const { return (Flags >> bit) & 1; }
  unsigned frameCount() {
    struct Dispatch {
      void *prev[111];
      unsigned (*GetFrameCount)(Sprite *);
    };
    return (*reinterpret_cast<Dispatch **>(this))->GetFrameCount(this);
  }
  AvmSprite *avm() {
    AvmObject *v = reinterpret_cast<AvmObject *>(
        reinterpret_cast<char *>(this) + size_t(AvmObjOffset) * 4);
    return v->methods->sprite(v);
  }
  void ExecuteFrameTags(unsigned);
  virtual void GotoFrame(unsigned);
};
// src: PC_PDB_2019 0x14226c690
void Sprite::GotoFrame(unsigned targetFrameNumber) {
  if (!IsFlagSet(11) || (Flags & 0x1000) || Depth < -1)
    return;
  int bound = int(frameCount()) - 1;
  int f = int(targetFrameNumber) < bound ? int(targetFrameNumber) : bound;
  unsigned target = f < 0 ? 0 : f;
  if (target < CurrentFrame) {
    Scaleform_GFx_DisplayList_MarkAllEntriesForRemoval(&mDisplayList, this, target ? target - 1 : 0);
    if (target >= 1) {
      TimelineSnapshot snapshot(
          this, root->pMovie->methods->GetHeap(root->pMovie), 1);
      Scaleform_GFx_TimelineSnapshot_MakeSnapshot(&snapshot, pDef, 0, target - 1);
      CurrentFrame = target;
      Scaleform_GFx_TimelineSnapshot_ExecuteSnapshot(&snapshot, this);
    } else
      CurrentFrame = target;
    if (AvmObjOffset) {
      AvmSprite *v = avm();
      v->methods->onFrame(v, target);
    }
    ExecuteFrameTags(target);
    Scaleform_GFx_DisplayList_UnloadMarkedObjects(&mDisplayList, this);
  } else if (target > CurrentFrame) {
    if (target > 1 && target > CurrentFrame + 1) {
      TimelineSnapshot snapshot(this, root->pMovie->heap, 0);
      Scaleform_GFx_TimelineSnapshot_MakeSnapshot(&snapshot, pDef, CurrentFrame + 1, target - 1);
      if (AvmObjOffset)
        for (unsigned i = CurrentFrame + 1; i < target; i++) {
          AvmSprite *v = avm();
          v->methods->onFrame(v, i);
        }
      CurrentFrame = target;
      Scaleform_GFx_TimelineSnapshot_ExecuteSnapshot(&snapshot, this);
    } else
      CurrentFrame = target;
    if (AvmObjOffset) {
      AvmSprite *v = avm();
      v->methods->onFrame(v, target);
    }
    ExecuteFrameTags(target);
  }
  PlayStatePriv = 1;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Sprite_GotoFrame

// @f4 0x14226d840  Scaleform/gfx/GFx_Sprite.cpp:163
#pragma push_macro("GFX_CANDIDATELIST_FONTNAME")
#pragma push_macro("GFX_CANDIDATELIST_LEVEL")
#pragma push_macro("SF_HEAP_NEW")
namespace ns_Scaleform_GFx_Sprite_SetIMECandidateListFont_FontResource {

// Scaleform::GFx::Sprite::SetIMECandidateListFont
// src: PC_PDB_2019 0x14226d840
// src: Scaleform GFx 4.3.28 Src\GFx\GFx_Sprite.cpp:156 (function body)

namespace Scaleform {

typedef uint64_t UPInt;
typedef uint8_t  UInt8;
typedef uint32_t UInt32;

struct AllocInfo;

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_MemoryHeap.h:84 (MemoryHeap; Alloc is vtable slot 10 in the game)
// Q14: virtuals before Alloc stand in as VirtualSlotNN placeholders; only Alloc's slot (10, +0x50) is used here.
class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void    VirtualSlot01() = 0;
    virtual void    VirtualSlot02() = 0;
    virtual void    VirtualSlot03() = 0;
    virtual void    VirtualSlot04() = 0;
    virtual void    VirtualSlot05() = 0;
    virtual void    VirtualSlot06() = 0;
    virtual void    VirtualSlot07() = 0;
    virtual void    VirtualSlot08() = 0;
    virtual void    VirtualSlot09() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_Memory.h:136
class Memory
{
public:
    static void* AllocInHeap(MemoryHeap* heap, UPInt size) { return heap->Alloc(size); }
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_RefCount.h:67
class RefCountImplCore
{
protected:
    volatile int    RefCount;

public:
    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_RefCount.h:143
class RefCountImpl : public RefCountImplCore
{
public:
    void    AddRef();
    void    Release();
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_RefCount.h:195 and SF_Memory.h:165 (heap operator new)
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    RefCountBaseStatImpl() { }

    void*   operator new(UPInt sz, MemoryHeap* heap)
    { void *p = Memory::AllocInHeap(heap, sz); return p; }
    void    operator delete(void *, MemoryHeap*) { }
    void    operator delete(void *p);
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_RefCount.h:242
// Q14: the memory stat ids (StatRender_Text_Mem etc.) are given as 0; they only feed the debug allocator info.
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
    enum { StatType = Stat };
    RefCountBase() : RefCountBaseStatImpl<RefCountImpl, Stat>() { }
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_RefCount.h:360 (Ptr)
template<class C>
class Ptr
{
protected:
    C   *pObject;

public:
    Ptr() : pObject(0)
    { }
    Ptr(C &robj) : pObject(&robj)
    { }
    Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    C* operator -> () const { return pObject; }
    operator C* () const    { return pObject; }
};

namespace Render {

// src: Scaleform GFx 4.3.28 Src\Render\Render_Font.h:119
class Font : public RefCountBase<Font, 0>
{
public:
    enum FontFlags
    {
        FF_NotResolved = 0x0040
    };

    virtual const char* GetName() const = 0;

    unsigned    GetFontFlags() const { return Flags; }
    bool        IsResolved() const   { return (Flags & FF_NotResolved) == 0; }

private:
    UInt32      Unknown10;   // +0x10 (fields this function does not use)
    UInt32      Unknown14;
    UInt32      Unknown18;
    unsigned    Flags;       // +0x1c
};

namespace Text {

class FontManagerBase;

// src: Scaleform GFx 4.3.28 Src\Render\Text\Text_FontManager.h:29
class FontHandle : public RefCountBase<FontHandle, 0>
{
protected:
    FontManagerBase*    pFontManager;
    unsigned            OverridenFontFlags;
    // Q14: StringLH FontName (one pointer, unused here) declared as a plain pointer to keep the file self-contained.
    const char*         FontName;
    float               FontScaleFactor;
    Ptr<Font>           pFont;
public:
    // Q14: the 4.3.28 header defines this constructor inline; the game calls it out of line (0x14226b010,
    // same GFx_Sprite.obj), so only its declaration is given here.
    FontHandle(FontManagerBase *pmanager, Font* pfont,
               const char* pfontName = 0, unsigned overridenFontFlags = 0);
    virtual ~FontHandle() {}

    Font*               GetFont() const { return pFont; }
};

// src: Scaleform GFx 4.3.28 Src\Render\Text\Text_FontManager.h:110
class FontManagerBase : public RefCountBase<FontManagerBase, 0>
{
public:
    struct FontSearchPathInfo;

    virtual ~FontManagerBase() {}

    virtual FontHandle*         CreateFontHandle(const char* pfontName, unsigned matchFontFlags,
        bool allowListOfFonts = true, FontSearchPathInfo* searchInfo = NULL) = 0;
};

} // namespace Text
} // namespace Render

namespace GFx {

class MovieDefImpl;

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_Resource.h (Resource; AddRef out of line in the game)
class Resource
{
public:
    void    AddRef();
    void    Release();
};

class MovieDef : public Resource
{
};

class MovieDefImpl : public MovieDef
{
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_FontManager.h:33
class FontHandle : public Render::Text::FontHandle
{
    friend class FontManager;

public:
    Ptr<MovieDef>   pSourceMovieDef;

    FontHandle(Render::Text::FontManagerBase *pmanager, Render::Font *pfont,
               const char* pfontName = 0, unsigned overridenFontFlags = 0,
               MovieDef* pdefImpl = 0)
        : Render::Text::FontHandle(pmanager, pfont, pfontName, overridenFontFlags),
          pSourceMovieDef(pdefImpl)
    {
    }
    inline ~FontHandle();
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_FontManager.h:83
class FontManager : public Render::Text::FontManagerBase
{
public:
    virtual FontHandle*     CreateFontHandle(const char* pfontName, unsigned matchFontFlags,
                                             bool allowListOfFonts = true, FontSearchPathInfo* searchInfo = NULL);

    void SetIMECandidateFont(FontHandle* pfont);
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_ResourceHandle.h:241
class ResourceBinding
{
    UPInt                       Unknown00[9];   // +0x00 (fields this function does not use)
    MovieDefImpl*               pOwnerDefImpl;  // +0x48
public:
    MovieDefImpl* GetOwnerDefImpl() const { return pOwnerDefImpl; }
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_FontResource.h:544
class FontResource : public Resource
{
    UPInt               Unknown00[3];   // +0x00 vtable and Resource fields
    Ptr<Render::Font>   pFont;          // +0x18
    ResourceBinding*    pBinding;       // +0x20
public:
    Render::Font*       GetFont()    const { return pFont; }
    ResourceBinding*    GetBinding() const { return pBinding; }
    inline const char*  GetName() const    { return pFont->GetName(); }
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_PlayerImpl.h:163
class MovieDefRootNode
{
    UPInt               Unknown00[7];   // +0x00 (fields this function does not use)
public:
    Ptr<FontManager>    pFontManager;   // +0x38
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_PlayerImpl.h:580
class MovieImpl
{
    UPInt               Unknown00[8];   // +0x00 (fields this function does not use)
    MemoryHeap*         pHeap;          // +0x40
public:
    MemoryHeap*         GetMovieHeap() const { return pHeap; }
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_ASMovieRootBase.h:57
class ASMovieRootBase
{
    UPInt               Unknown00[2];   // +0x00 (fields this function does not use)
    MovieImpl*          pMovieImpl;     // +0x10
public:
    MovieImpl* GetMovieImpl() const  { return pMovieImpl; }
};

class AvmInteractiveObjBase;
class AvmSpriteBase;

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_DisplayObject.h:62
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase() {}

    virtual AvmInteractiveObjBase*    ToAvmInteractiveObjBase() = 0;
    virtual AvmSpriteBase*            ToAvmSpriteBase() = 0;
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_Sprite.h:32 (CheckCandidateListLevel is vtable slot 33 in the game)
// Q14: the pure virtuals between ToAvmSpriteBase and CheckCandidateListLevel stand in as VirtualSlotNN placeholders.
// The game calls CheckCandidateListLevel at +0x108 (slot 33); the 4.3.28 hierarchy puts it at +0x110, so the
// game's Scaleform revision has one virtual fewer above it.
class AvmSpriteBase : public AvmDisplayObjBase
{
public:
    virtual void VirtualSlot03() = 0;
    virtual void VirtualSlot04() = 0;
    virtual void VirtualSlot05() = 0;
    virtual void VirtualSlot06() = 0;
    virtual void VirtualSlot07() = 0;
    virtual void VirtualSlot08() = 0;
    virtual void VirtualSlot09() = 0;
    virtual void VirtualSlot10() = 0;
    virtual void VirtualSlot11() = 0;
    virtual void VirtualSlot12() = 0;
    virtual void VirtualSlot13() = 0;
    virtual void VirtualSlot14() = 0;
    virtual void VirtualSlot15() = 0;
    virtual void VirtualSlot16() = 0;
    virtual void VirtualSlot17() = 0;
    virtual void VirtualSlot18() = 0;
    virtual void VirtualSlot19() = 0;
    virtual void VirtualSlot20() = 0;
    virtual void VirtualSlot21() = 0;
    virtual void VirtualSlot22() = 0;
    virtual void VirtualSlot23() = 0;
    virtual void VirtualSlot24() = 0;
    virtual void VirtualSlot25() = 0;
    virtual void VirtualSlot26() = 0;
    virtual void VirtualSlot27() = 0;
    virtual void VirtualSlot28() = 0;
    virtual void VirtualSlot29() = 0;
    virtual void VirtualSlot30() = 0;
    virtual void VirtualSlot31() = 0;
    virtual void VirtualSlot32() = 0;
    virtual bool CheckCandidateListLevel(int) const { return false; }
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_DisplayObject.h:682/705
class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();

    AvmDisplayObjBase*      GetAvmObjImpl();

protected:
    UPInt                   Unknown08[3];   // +0x08 (fields this function does not use)
    ASMovieRootBase*        pASRoot;        // +0x20
    UInt8                   Unknown28[0x45];
    UInt8                   AvmObjOffset;   // +0x6d offset*4 from the beginning of the obj to AvmDisplayObjBase
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_DisplayObject.h:948
inline AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
{
    return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<UInt32*>(this) + AvmObjOffset);
}

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_DisplayObjContainer.h:45
class DisplayObjContainer : public DisplayObjectBase
{
protected:
    UPInt                   Unknown70[19];     // +0x70 (fields this function does not use)
    MovieDefRootNode*       pRootNode;         // +0x108
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_Sprite.h:59
class Sprite : public DisplayObjContainer
{
public:
    void SetIMECandidateListFont(FontResource* pfont);

    MemoryHeap*       GetMovieHeap() const;
private:
    AvmSpriteBase*    GetAvmSprite()
    {
        return GetAvmObjImpl()->ToAvmSpriteBase();
    }
};

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_Sprite.cpp:38
inline MemoryHeap* Sprite::GetMovieHeap() const
{
    return pASRoot->GetMovieImpl()->GetMovieHeap();
}

// src: Scaleform GFx 4.3.28 Src\GFx\IME\GFx_IMEManager.h:31
#define GFX_CANDIDATELIST_LEVEL 9999
#define GFX_CANDIDATELIST_FONTNAME "$IMECandidateListFont"
#define SF_HEAP_NEW(pheap)        new(pheap)

// src: Scaleform GFx 4.3.28 Src\GFx\GFx_Sprite.cpp:156
void Sprite::SetIMECandidateListFont(FontResource* pfont)
{
    if(!GetAvmSprite()->CheckCandidateListLevel(GFX_CANDIDATELIST_LEVEL))
        return;

    // Q14: SF_ASSERT(pRootNode) is empty in shipping builds and is omitted.
    if (!pRootNode)
        return;
    if (!pRootNode->pFontManager)
        return;
    ResourceBinding* pbinding = pfont->GetBinding();
    Ptr<FontHandle> pfontHandle;
    if (pfont->GetFont()->IsResolved())
    {
        MovieDefImpl* pdefImpl = pbinding ? pbinding->GetOwnerDefImpl() : NULL;
        pfontHandle = *SF_HEAP_NEW(GetMovieHeap()) FontHandle(NULL, pfont->GetFont(), GFX_CANDIDATELIST_FONTNAME, 0, pdefImpl);
    }
    else
    {
        Ptr<FontHandle> ptmp = *pRootNode->pFontManager->CreateFontHandle(pfont->GetName(), pfont->GetFont()->GetFontFlags(), false);
        if (ptmp)
            pfontHandle = *SF_HEAP_NEW(GetMovieHeap()) FontHandle(NULL, ptmp->GetFont(), GFX_CANDIDATELIST_FONTNAME, 0, ptmp->pSourceMovieDef);
    }
    if (pfontHandle)
        pRootNode->pFontManager->SetIMECandidateFont(pfontHandle);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Sprite_SetIMECandidateListFont_FontResource
#pragma pop_macro("GFX_CANDIDATELIST_FONTNAME")
#pragma pop_macro("GFX_CANDIDATELIST_LEVEL")
#pragma pop_macro("SF_HEAP_NEW")
