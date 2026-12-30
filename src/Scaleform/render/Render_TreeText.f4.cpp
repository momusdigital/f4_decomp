// Functions of Scaleform/render/Render_TreeText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <cstddef>
#include <cstdint>
#include <windows.h>

// @f4 0x1423f1e20  Scaleform/render/Render_TreeText.cpp:126
namespace ns_Scaleform_Render_TreeText_NodeData_CloneCreate {
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry;
class EntryData;
class Context;
} } }
namespace Scaleform { namespace Render { namespace TreeText {
class NodeData;
} } }

Scaleform::Render::ContextImpl::Entry* Scaleform_Render_TreeText_NodeData_CloneCreate(
    Scaleform::Render::TreeText::NodeData* source,
    Scaleform::Render::ContextImpl::Context* context);

namespace Scaleform { namespace Render { namespace ContextImpl {

class Allocator {
public:
    virtual void* slot00() = 0;
    virtual void* slot01() = 0;
    virtual void* slot02() = 0;
    virtual void* slot03() = 0;
    virtual void* slot04() = 0;
    virtual void* slot05() = 0;
    virtual void* slot06() = 0;
    virtual void* slot07() = 0;
    virtual void* slot08() = 0;
    virtual void* slot09() = 0;
    virtual void* Alloc(std::size_t size, std::size_t align) = 0;
};

class Context {
public:
    Allocator* allocator;

private:
    Entry* createEntryHelper(EntryData* data);
    friend Entry* ns_Scaleform_Render_TreeText_NodeData_CloneCreate::Scaleform_Render_TreeText_NodeData_CloneCreate(TreeText::NodeData*, Context*);
};

template <class T>
struct NonlocalCloneArg {
    T* source;
    explicit NonlocalCloneArg(T* s) : source(s) {}
    NonlocalCloneArg(const NonlocalCloneArg& other) : source(other.source) {}
};

} } }

namespace Scaleform { namespace Render { namespace TreeText {

class NodeData {
public:
    NodeData(ContextImpl::NonlocalCloneArg<NodeData> arg);
};

} } }

Scaleform::Render::ContextImpl::Entry* Scaleform_Render_TreeText_NodeData_CloneCreate(
    Scaleform::Render::TreeText::NodeData* source,
    Scaleform::Render::ContextImpl::Context* context)
{
    Scaleform::Render::ContextImpl::NonlocalCloneArg<
        Scaleform::Render::TreeText::NodeData> arg(source);
    Scaleform::Render::ContextImpl::Allocator* allocator = context->allocator;
    void* memory = allocator->Alloc(0xb0, 0);
    Scaleform::Render::TreeText::NodeData* clone =
        static_cast<Scaleform::Render::TreeText::NodeData*>(memory);
    if (clone) {
        ::new (clone)
            Scaleform::Render::TreeText::NodeData(arg);
    }
    return context->createEntryHelper(
        reinterpret_cast<Scaleform::Render::ContextImpl::EntryData*>(clone));
}
}   // namespace ns_Scaleform_Render_TreeText_NodeData_CloneCreate

// @f4 0x1423f1f50  Scaleform/render/Render_TreeText.cpp:476
namespace ns_Scaleform_Render_TreeText_GetAlignment {
// src: PC_PDB_2019 0x1423f1f50
// TreeText reports the alignment of the paragraph format of the text it renders. TreeText objects live in 4 KB
// pages whose 0x38-byte header is followed by one 56-byte slot per object, so the object's slot index follows
// from its address inside the page. A page slot carries the text object of the page's tree (at 0x90), and the
// text object holds the styled text (at 0x10) the paragraph format is read from.

namespace Scaleform { namespace Render {

namespace Text
{
    class TextFormat;

    class ParagraphFormat
    {
    public:
        void*    pTextFormat;   // 0x00
        int      RefCount;      // 0x08
        uint64_t Param0;        // 0x10
        uint64_t Param1;        // 0x18
        uint16_t Leading;       // 0x20
        uint16_t Flags;         // 0x22: bit 0 = alignment set, bits 9-10 = alignment kind
        uint16_t Reserved;      // 0x24

        ParagraphFormat()
            : pTextFormat(0), RefCount(1), Param0(0), Param1(0), Leading(0), Flags(0) {}
        ~ParagraphFormat();
    };

    class StyledText
    {
    public:
        void GetTextAndParagraphFormat(TextFormat* pformat, ParagraphFormat* pparaformat,
                                       uint64_t start, uint64_t end);
    };
}

class TreeNode
{
public:
    unsigned char Data[0x38];
};

class TreeTextObject
{
public:
    unsigned char Reserved[0x10];
    Text::StyledText* pStyledText;  // 0x10
};

class TreeTextSlot
{
public:
    unsigned char Reserved[0x90];
    TreeTextObject* pTextObject;    // 0x90
};

class TreeTextSlotList
{
public:
    unsigned char Reserved[0x28];
    TreeTextSlot* Slots[1];         // 0x28
};

class TreeTextPage
{
public:
    unsigned char Reserved[0x20];
    TreeTextSlotList* pSlots;       // 0x20
};

class TreeText : public TreeNode
{
public:
    enum Alignment
    {
        Align_Left = 0,
        Align_Center = 1,
        Align_Right = 2,
        Align_Justify = 3
    };

    Alignment GetAlignment() const;
};

TreeText::Alignment TreeText::GetAlignment() const
{
    uintptr_t address = reinterpret_cast<uintptr_t>(this);
    uintptr_t pageAddress = address & ~static_cast<uintptr_t>(0xFFF);
    unsigned slotIndex = static_cast<unsigned>((static_cast<intptr_t>(address - pageAddress) - 0x38)
                                             / static_cast<intptr_t>(sizeof(TreeText)));

    TreeTextSlot* pslot = reinterpret_cast<const TreeTextPage*>(pageAddress)->pSlots->Slots[slotIndex];
    if (pslot->pTextObject)
    {
        Text::ParagraphFormat parafmt;
        pslot->pTextObject->pStyledText->GetTextAndParagraphFormat(0, &parafmt, 0, static_cast<uint64_t>(-1));

        Alignment alignment = Align_Center;
        if (parafmt.Flags & 1)
        {
            switch ((parafmt.Flags >> 9) & 3)
            {
            case 1:
                break;
            case 2:
                alignment = Align_Justify;
                break;
            case 3:
                alignment = Align_Right;
                break;
            default:
                alignment = Align_Left;
                break;
            }
        }
        else
            alignment = Align_Left;
        return alignment;
    }
    return Align_Left;
}

}}
}   // namespace ns_Scaleform_Render_TreeText_GetAlignment

// @f4 0x1423f2e30  Scaleform/render/Render_TreeText.cpp:453
namespace ns_Scaleform_Render_TreeText_SetAlignment {
namespace Scaleform {
class MemoryHeap;

namespace Render {
namespace Text {
class ParagraphFormat {
public:
    enum AlignType { Align_Left, Align_Right, Align_Justify, Align_Center };

    ParagraphFormat()
        : pHeap(nullptr), RefCount(1), pTabStops(nullptr), pBulletData(nullptr), Indent(0), PresentMask(0) {}
    ~ParagraphFormat();
    ParagraphFormat Merge(const ParagraphFormat&) const;

    void SetAlignment(AlignType align) {
        PresentMask = static_cast<unsigned short>((PresentMask & ~0x600) | ((align & 3) << 9) | 1);
    }

private:
    MemoryHeap* pHeap;
    unsigned RefCount;
    unsigned* pTabStops;
    void* pBulletData;
    short Indent;
    unsigned short PresentMask;
};

class StyledText {
    unsigned char TextState[0x30];
    const ParagraphFormat* pDefaultParagraphFormat;

public:
    const ParagraphFormat& GetDefaultParagraphFormat() const { return *pDefaultParagraphFormat; }
    void SetDefaultParagraphFormat(const ParagraphFormat&);
};

class DocView {
    unsigned char ViewState[0x10];
    StyledText* pDocument;

public:
    StyledText* GetStyledText() const { return pDocument; }
    void SetParagraphFormat(const ParagraphFormat&, size_t start, size_t end);
    void SetDefaultParagraphFormat(const ParagraphFormat& format) {
        pDocument->SetDefaultParagraphFormat(pDocument->GetDefaultParagraphFormat().Merge(format));
    }
};
}

namespace ContextImpl {
class EntryData;
struct EntryPage;

class Entry {
    unsigned char EntryState[0x28];
    Entry* pNextPropagate;
    unsigned char EntryEnd[8];

protected:
    EntryData* getWritableData(unsigned changes);
    void addToPropagateImpl();
    void AddToPropagate() { if (!pNextPropagate) addToPropagateImpl(); }
    EntryData* GetReadOnlyData() const;
};

struct EntryDataPage {
    unsigned char PageState[0x28];
    EntryData* Entries[1];
};

struct EntryPage {
    unsigned char PageState[0x20];
    EntryDataPage* pDataPage;
    unsigned char PageEnd[0x10];
    Entry Entries[1];
};

inline EntryData* Entry::GetReadOnlyData() const {
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    const unsigned index = static_cast<unsigned>(
        (reinterpret_cast<const char*>(this) - reinterpret_cast<const char*>(page->Entries)) / ptrdiff_t(sizeof(Entry)));
    return page->pDataPage->Entries[index];
}

class EntryData {};
}

class TreeText : public ContextImpl::Entry {
    class NodeData : public ContextImpl::EntryData {
        unsigned char NodeState[0x90];

    public:
        Text::DocView* pDocView;
        unsigned char TextState[8];
        unsigned char Flags;
    };

public:
    enum Alignment { Align_Left, Align_Right, Align_Center, Align_Justify };
    void SetAlignment(Alignment align);
};

// src: PC_PDB_2019 0x1423f2e30
void TreeText::SetAlignment(Alignment align) {
    const NodeData* data = static_cast<const NodeData*>(GetReadOnlyData());
    if (data->pDocView) {
        Text::ParagraphFormat::AlignType paragraphAlign;
        switch (align) {
        case Align_Right: paragraphAlign = Text::ParagraphFormat::Align_Right; break;
        case Align_Center: paragraphAlign = Text::ParagraphFormat::Align_Center; break;
        case Align_Justify: paragraphAlign = Text::ParagraphFormat::Align_Justify; break;
        default: paragraphAlign = Text::ParagraphFormat::Align_Left; break;
        }
        Text::ParagraphFormat format;
        format.SetAlignment(paragraphAlign);
        data->pDocView->SetParagraphFormat(format, 0, size_t(-1));
        data->pDocView->SetDefaultParagraphFormat(format);
    }
    static_cast<NodeData*>(getWritableData(0x400))->Flags |= 1;
    AddToPropagate();
}
}
}
}   // namespace ns_Scaleform_Render_TreeText_SetAlignment

// @f4 0x1423f3130  Scaleform/render/Render_TreeText.cpp:293
namespace ns_Scaleform_Render_TreeText_SetColor {
namespace Scaleform {
class SysAllocPaged;

class MemoryHeap {
public:
    struct HeapDesc;
    struct AllocInfo;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* allocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* allocation, size_t size);
    virtual void Free(void* allocation);
    virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info);
    virtual void* AllocAutoHeap(const void* address, size_t size, size_t alignment, const AllocInfo* info);
    virtual MemoryHeap* GetAllocHeap(const void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Render {
class Color {
public:
    Color(const Color& color) : Raw(color.Raw) {}
    unsigned Raw;
};

namespace Text {
class TextAllocator {
    char AllocatorState[0x30];

public:
    MemoryHeap* pHeap;
};

class TextFormat {
    char FormatState[0x40];
    unsigned ColorValue;
    char TextFormatState[6];
    unsigned short PresentMask;

public:
    explicit TextFormat(MemoryHeap* heap);
    ~TextFormat();
    TextFormat Merge(const TextFormat& format) const;
    void SetColor(const Color& color)
    {
        ColorValue = color.Raw;
        PresentMask |= 1;
    }
};

class StyledText {
    char TextState[0x10];
    TextAllocator* pAllocator;
    char ParagraphState[0x20];
    const TextFormat* pDefaultTextFormat;

public:
    MemoryHeap* GetHeap() const
    {
        return !pAllocator ? Scaleform_Memory_pGlobalHeap->GetAllocHeap(this) : pAllocator->pHeap;
    }
    const TextFormat& GetDefaultTextFormat() const { return *pDefaultTextFormat; }
    void SetDefaultTextFormat(const TextFormat& format);
};

class DocView {
    char ViewState[0x10];
    StyledText* pDocument;

public:
    MemoryHeap* GetHeap() const { return pDocument->GetHeap(); }
    void SetTextFormat(const TextFormat& format, size_t start, size_t end);
    void SetDefaultTextFormat(const TextFormat& format)
    {
        pDocument->SetDefaultTextFormat(pDocument->GetDefaultTextFormat().Merge(format));
    }
};
} // namespace Text

namespace ContextImpl {
class EntryData {};
struct EntryPage;

class Entry {
    char EntryState[0x28];
    Entry* pNextPropagate;
    char EntryEnd[8];

protected:
    EntryData* getWritableData(unsigned changes);
    void addToPropagateImpl();
    void AddToPropagate()
    {
        if (!pNextPropagate)
            addToPropagateImpl();
    }
    EntryData* GetReadOnlyData() const;
};

struct EntryDataPage {
    char PageState[0x28];
    EntryData* Entries[1];
};

struct EntryPage {
    char PageState[0x20];
    EntryDataPage* pDataPage;
    char PageEnd[0x10];
    Entry Entries[1];
};

inline EntryData* Entry::GetReadOnlyData() const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    const unsigned index = static_cast<unsigned>(
        (reinterpret_cast<const char*>(this) - reinterpret_cast<const char*>(page->Entries)) / ptrdiff_t(sizeof(Entry)));
    return page->pDataPage->Entries[index];
}
} // namespace ContextImpl

class TreeText : public ContextImpl::Entry {
    enum { Change_Text = 0x400, LayoutDirty = 1 };
    class NodeData : public ContextImpl::EntryData {
        char NodeState[0x90];

    public:
        Text::DocView* pDocView;
        char TextState[8];
        unsigned char Flags;
    };

public:
    void SetColor(Color color, size_t start, size_t end);
};

// src: PC_PDB_2019 0x1423f3130
void TreeText::SetColor(Color color, size_t start, size_t end)
{
    const NodeData* data = static_cast<const NodeData*>(GetReadOnlyData());
    if (data->pDocView) {
        Text::TextFormat format(data->pDocView->GetHeap());
        format.SetColor(color);
        data->pDocView->SetTextFormat(format, start, end);
        data->pDocView->SetDefaultTextFormat(format);
    }
    static_cast<NodeData*>(getWritableData(Change_Text))->Flags |= LayoutDirty;
    AddToPropagate();
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeText_SetColor

// @f4 0x1423f3760  Scaleform/render/Render_TreeText.cpp:308
namespace ns_Scaleform_Render_TreeText_SetFont {
namespace Scaleform {
class SysAllocPaged;

class MemoryHeap {
public:
    struct HeapDesc;
    struct AllocInfo;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* allocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* allocation, size_t size);
    virtual void Free(void* allocation);
    virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info);
    virtual void* AllocAutoHeap(const void* address, size_t size, size_t alignment, const AllocInfo* info);
    virtual MemoryHeap* GetAllocHeap(const void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Render {
namespace Text {
class TextAllocator {
    char AllocatorState[0x30];

public:
    MemoryHeap* pHeap;
};

class TextFormat {
    char FormatState[0x40];
    unsigned ColorValue;
    char TextFormatState[6];
    unsigned short PresentMask;

public:
    explicit TextFormat(MemoryHeap* heap);
    ~TextFormat();
    TextFormat Merge(const TextFormat& format) const;
    void SetFontName(const char* name, size_t length);
};

class StyledText {
    char TextState[0x10];
    TextAllocator* pAllocator;
    char ParagraphState[0x20];
    const TextFormat* pDefaultTextFormat;

public:
    MemoryHeap* GetHeap() const
    {
        return !pAllocator ? Scaleform_Memory_pGlobalHeap->GetAllocHeap(this) : pAllocator->pHeap;
    }
    const TextFormat& GetDefaultTextFormat() const { return *pDefaultTextFormat; }
    void SetDefaultTextFormat(const TextFormat& format);
};

class DocView {
    char ViewState[0x10];
    StyledText* pDocument;

public:
    MemoryHeap* GetHeap() const { return pDocument->GetHeap(); }
    void SetTextFormat(const TextFormat& format, size_t start, size_t end);
    void SetDefaultTextFormat(const TextFormat& format)
    {
        pDocument->SetDefaultTextFormat(pDocument->GetDefaultTextFormat().Merge(format));
    }
};
} // namespace Text

namespace ContextImpl {
class EntryData {};
struct EntryPage;

class Entry {
    char EntryState[0x28];
    Entry* pNextPropagate;
    char EntryEnd[8];

protected:
    EntryData* getWritableData(unsigned changes);
    void addToPropagateImpl();
    void AddToPropagate()
    {
        if (!pNextPropagate)
            addToPropagateImpl();
    }
    EntryData* GetReadOnlyData() const;
};

struct EntryDataPage {
    char PageState[0x28];
    EntryData* Entries[1];
};

struct EntryPage {
    char PageState[0x20];
    EntryDataPage* pDataPage;
    char PageEnd[0x10];
    Entry Entries[1];
};

inline EntryData* Entry::GetReadOnlyData() const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    const unsigned index = static_cast<unsigned>(
        (reinterpret_cast<const char*>(this) - reinterpret_cast<const char*>(page->Entries)) / ptrdiff_t(sizeof(Entry)));
    return page->pDataPage->Entries[index];
}
} // namespace ContextImpl

class TreeText : public ContextImpl::Entry {
    enum { Change_Text = 0x400, LayoutDirty = 1 };
    class NodeData : public ContextImpl::EntryData {
        char NodeState[0x90];

    public:
        Text::DocView* pDocView;
        char TextState[8];
        unsigned char Flags;
    };

public:
    void SetFont(const char* fontName, size_t start, size_t end);
};

// src: PC_PDB_2019 0x1423f3760
void TreeText::SetFont(const char* pfontName, size_t startPos, size_t endPos)
{
    const NodeData* data = static_cast<const NodeData*>(GetReadOnlyData());
    if (data->pDocView) {
        Text::TextFormat fmt(data->pDocView->GetHeap());
        fmt.SetFontName(pfontName, size_t(-1));
        data->pDocView->SetTextFormat(fmt, startPos, endPos);
        data->pDocView->SetDefaultTextFormat(fmt);
    }
    static_cast<NodeData*>(getWritableData(Change_Text))->Flags |= LayoutDirty;
    AddToPropagate();
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeText_SetFont

// @f4 0x1423f38b0  Scaleform/render/Render_TreeText.cpp:323
namespace ns_Scaleform_Render_TreeText_SetFontSize {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeText.cpp, TreeText::SetFontSize
// src: PC_PDB_2019 0x1423f38b0


namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned short UInt16;

class MemoryHeap
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual MemoryHeap* GetHeapByAddress(const void* p);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {

namespace ContextImpl {

class EntryData
{
public:
    unsigned char reserved[0xa0];
    unsigned char flags;
};

struct Entry
{
protected:
    EntryData* getWritableData(unsigned int mask);
    void addToPropagateImpl();
};

}

namespace Text {

class TextFormat
{
    void* pad0;
    unsigned char pad1[0x3c];
    short LetterSpacing;
    UInt16 FontSize;
    UInt16 pad48;
    UInt16 PresentMask;
    unsigned char pad4c[4];
public:
    enum { PresentMask_FontSize = 8 };
    TextFormat(MemoryHeap* pheap);
    ~TextFormat();
    TextFormat Merge(const TextFormat& fmt) const;
    void SetFontSize(float fontSize)
    {
        FontSize = (fontSize < 3276.8f) ? (UInt16)(fontSize * 20.0f) : (UInt16)65535u;
        PresentMask |= PresentMask_FontSize;
    }
};

class TextAllocator
{
    unsigned char pad[0x30];
    MemoryHeap* pHeap;
public:
    MemoryHeap* GetHeap() const { return pHeap; }
};

class StyledText
{
    unsigned char pad0[0x10];
    TextAllocator* pTextAllocator;
    unsigned char pad18[0x18];
    void* pDefaultParagraphFormat;
    TextFormat* pDefaultTextFormat;
public:
    MemoryHeap* GetHeap() const
    {
        if (!pTextAllocator)
            return Scaleform_Memory_pGlobalHeap->GetHeapByAddress(this);
        return pTextAllocator->GetHeap();
    }
    const TextFormat* GetDefaultTextFormat() const { return pDefaultTextFormat; }
    void SetDefaultTextFormat(const TextFormat& fmt);
};

class DocView
{
    unsigned char pad[0x10];
public:
    StyledText* pDocument;
    MemoryHeap* GetHeap() const { return pDocument->GetHeap(); }
    const TextFormat* GetDefaultTextFormat() const { return pDocument->GetDefaultTextFormat(); }
    void SetDefaultTextFormat(const TextFormat& fmt) { pDocument->SetDefaultTextFormat(fmt); }
    void SetTextFormat(const TextFormat& fmt, UPInt startPos, UPInt endPos);
};

}

struct NodeRecord
{
    unsigned char reserved[0x90];
    Text::DocView* pDocView;
};

struct NodeTable
{
    unsigned char reserved[0x28];
    NodeRecord* records[1];
};

struct NodePage
{
    unsigned char reserved[0x20];
    NodeTable* table;
};

struct TreeText : ContextImpl::Entry
{
    unsigned char reserved[0x28];
    void* propagationLink;

public:
    void SetFontSize(float fontSize, UPInt startPos, UPInt endPos);
    static void UpdateDefaultTextFormat(Text::DocView* pdoc, const Text::TextFormat& fmt)
    {
        const Text::TextFormat* ptextFmt = pdoc->GetDefaultTextFormat();
        pdoc->SetDefaultTextFormat(ptextFmt->Merge(fmt));
    }
};

void TreeText::SetFontSize(float fontSize, UPInt startPos, UPInt endPos)
{
    NodePage* page = reinterpret_cast<NodePage*>(
        reinterpret_cast<uintptr_t>(this) & static_cast<uintptr_t>(0xfffffffffffff000ULL));
    intptr_t offset = reinterpret_cast<char*>(this) - reinterpret_cast<char*>(page) - 0x38;
    unsigned int index = static_cast<unsigned int>(offset / 0x38);
    NodeRecord* record = page->table->records[index];

    if (record->pDocView)
    {
        Text::TextFormat fmt(record->pDocView->GetHeap());
        fmt.SetFontSize(fontSize);
        record->pDocView->SetTextFormat(fmt, startPos, endPos);
        UpdateDefaultTextFormat(record->pDocView, fmt);
    }

    ContextImpl::EntryData* data = getWritableData(0x400);
    data->flags |= 1;
    if (!propagationLink)
        addToPropagateImpl();
}

}
}
}   // namespace ns_Scaleform_Render_TreeText_SetFontSize

// @f4 0x1423f3a10  Scaleform/render/Render_TreeText.cpp:338
namespace ns_Scaleform_Render_TreeText_SetFontStyle {
namespace Scaleform {
class SysAllocPaged;

class MemoryHeap {
public:
    struct HeapDesc;
    struct AllocInfo;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* allocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* allocation, size_t size);
    virtual void Free(void* allocation);
    virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info);
    virtual void* AllocAutoHeap(const void* address, size_t size, size_t alignment, const AllocInfo* info);
    virtual MemoryHeap* GetAllocHeap(const void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Render {
namespace Text {
class Allocator {
    char AllocatorState[0x30];

public:
    MemoryHeap* pHeap;
};

class TextFormat {
    char FormatState[0x40];
    unsigned ColorValue;
    char TextFormatState[6];
    unsigned short PresentMask;

public:
    explicit TextFormat(MemoryHeap* heap);
    ~TextFormat();
    TextFormat Merge(const TextFormat& format) const;
    void SetBold(bool bold);
    void SetItalic(bool italic);
};

class StyledText {
    char TextState[0x10];
    Allocator* pAllocator;
    char ParagraphState[0x20];
    const TextFormat* pDefaultTextFormat;

public:
    MemoryHeap* GetHeap() const
    {
        return !pAllocator ? Scaleform_Memory_pGlobalHeap->GetAllocHeap(this) : pAllocator->pHeap;
    }
    const TextFormat& GetDefaultTextFormat() const { return *pDefaultTextFormat; }
    void SetDefaultTextFormat(const TextFormat& format);
};

class DocView {
    char ViewState[0x10];
    StyledText* pDocument;

public:
    MemoryHeap* GetHeap() const { return pDocument->GetHeap(); }
    void SetTextFormat(const TextFormat& format, size_t start, size_t end);
    void SetDefaultTextFormat(const TextFormat& format)
    {
        pDocument->SetDefaultTextFormat(pDocument->GetDefaultTextFormat().Merge(format));
    }
};
} // namespace Text

namespace ContextImpl {
class EntryData {};
struct EntryPage;

class Entry {
    char EntryState[0x28];
    Entry* pNextPropagate;
    char EntryEnd[8];

protected:
    EntryData* getWritableData(unsigned changes);
    void addToPropagateImpl();
    void AddToPropagate()
    {
        if (!pNextPropagate)
            addToPropagateImpl();
    }
    EntryData* GetReadOnlyData() const;
};

struct EntryDataPage {
    char PageState[0x28];
    EntryData* Entries[1];
};

struct EntryPage {
    char PageState[0x20];
    EntryDataPage* pDataPage;
    char PageEnd[0x10];
    Entry Entries[1];
};

inline EntryData* Entry::GetReadOnlyData() const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    const unsigned index = static_cast<unsigned>(
        (reinterpret_cast<const char*>(this) - reinterpret_cast<const char*>(page->Entries)) / ptrdiff_t(sizeof(Entry)));
    return page->pDataPage->Entries[index];
}
} // namespace ContextImpl

class TreeText : public ContextImpl::Entry {
    enum { Change_Text = 0x400, LayoutDirty = 1 };
    class NodeData : public ContextImpl::EntryData {
        char NodeState[0x90];

    public:
        Text::DocView* pDocView;
        char TextState[8];
        unsigned char Flags;
    };

public:
    enum FontStyle { Normal, Bold, Italic, BoldItalic };
    void SetFontStyle(FontStyle style, size_t start, size_t end);
};

// src: PC_PDB_2019 0x1423f3a10
void TreeText::SetFontStyle(FontStyle fontStyle, size_t startPos, size_t endPos)
{
    const NodeData* data = static_cast<const NodeData*>(GetReadOnlyData());
    if (data->pDocView) {
        Text::TextFormat fmt(data->pDocView->GetHeap());
        switch (fontStyle) {
        case Normal:
            fmt.SetBold(false);
            fmt.SetItalic(false);
            break;
        case Bold:
            fmt.SetBold(true);
            fmt.SetItalic(false);
            break;
        case Italic:
            fmt.SetBold(false);
            fmt.SetItalic(true);
            break;
        case BoldItalic:
            fmt.SetBold(true);
            fmt.SetItalic(true);
            break;
        }
        data->pDocView->SetTextFormat(fmt, startPos, endPos);
        data->pDocView->SetDefaultTextFormat(fmt);
    }
    static_cast<NodeData*>(getWritableData(Change_Text))->Flags |= LayoutDirty;
    AddToPropagate();
}
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeText_SetFontStyle

// @f4 0x1423f4250  Scaleform/render/Render_TreeText.cpp:386
namespace ns_Scaleform_Render_TreeText_SetUnderline {
struct LogTarget;
struct MovieState;

struct MemoryHeap
{
    virtual ~MemoryHeap();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual LogTarget* GetLog(const MovieState* state);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class TextFormat;
void Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(TextFormat* text, LogTarget* log);
void Scaleform_Render_Text_TextFormat_dtor(TextFormat* text);

class TextFormat
{
public:
    TextFormat(LogTarget* log) { Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(this, log); }
    ~TextFormat() { Scaleform_Render_Text_TextFormat_dtor(this); }

    void Scaleform_Render_Text_TextFormat_SetUnderline(bool enabled);

    uint64_t pAllocator;
    uint64_t unk08;
    uint64_t FontList_pData;
    uint64_t FontList_pHeap;
    uint64_t Url_pData;
    uint64_t Url_pHeap;
    uint64_t pImageDesc;
    uint64_t pFontHandle;
    uint64_t unk40;
    uint64_t unk48;
};

struct TraceFormatter
{
    TextFormat Scaleform_Render_Text_TextFormat_Merge(const TextFormat& text);
};

struct LogOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    LogTarget* log;
};

struct MovieState
{
    uint64_t unk00;
    uint64_t unk08;
    LogOwner* owner;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    TraceFormatter* formatter;

    void Scaleform_Render_Text_StyledText_SetDefaultTextFormat(const TextFormat& text);

    TraceFormatter* GetFormatter() const { return formatter; }
    LogTarget* GetLogTarget() const { return !owner ? Scaleform_Memory_pGlobalHeap->GetLog(this) : owner->log; }
};

struct ScriptVM
{
    uint64_t unk00;
    uint64_t unk08;
    MovieState* state;

    void Scaleform_Render_Text_DocView_SetTextFormat(TextFormat& text, void* source, void* target);

};

struct MovieRoot
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pMovieImpl;
    uint64_t pASSupport_pObject;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t MemContext_pObject;
    uint64_t pAVM_pObject;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t ExternalIntfRetVal_Bonus;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pInvokeAliases;
    uint64_t unk88;
    ScriptVM* vm;
};

struct RootTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    MovieRoot* roots[1];
};

struct DisplayFlags
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint8_t flags;
};

struct TreeText
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;

    DisplayFlags* Scaleform_Render_ContextImpl_Entry_getWritableData(uint32_t kind);
    void Scaleform_Render_ContextImpl_Entry_addToPropagateImpl();
    void Scaleform_Render_TreeText_SetUnderline(bool enabled, void* source, void* target);
};

struct DisplayPage
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    RootTable* table;
    uint64_t unk28;
    uint64_t unk30;
    TreeText entries[1];
};

// Builds a trace text for the entry's movie and hands it to the script VM, then sets bit 0 in the entry's
// kind 0x400 block and calls Scaleform_Render_ContextImpl_Entry_addToPropagateImpl when unk28 is empty.
void TreeText::Scaleform_Render_TreeText_SetUnderline(bool underline, void* startPos, void* endPos)
{
    DisplayPage* page = reinterpret_cast<DisplayPage*>(reinterpret_cast<uintptr_t>(this) & ~static_cast<uintptr_t>(0xFFF));
    uint32_t index = static_cast<uint32_t>(this - page->entries);
    MovieRoot* root = page->table->roots[index];
    if (root->vm)
    {
        LogTarget* log = root->vm->state->GetLogTarget();
        TextFormat fmt(log);
        fmt.Scaleform_Render_Text_TextFormat_SetUnderline(underline);
        root->vm->Scaleform_Render_Text_DocView_SetTextFormat(fmt, startPos, endPos);
        ScriptVM* vm = root->vm;
        vm->state->Scaleform_Render_Text_StyledText_SetDefaultTextFormat(vm->state->GetFormatter()->Scaleform_Render_Text_TextFormat_Merge(fmt));
    }
    Scaleform_Render_ContextImpl_Entry_getWritableData(0x400)->flags |= 1;
    if (!unk28)
        Scaleform_Render_ContextImpl_Entry_addToPropagateImpl();
}
}   // namespace ns_Scaleform_Render_TreeText_SetUnderline

// @f4 0x1423f4580  Scaleform/render/Render_TreeText.cpp:96
namespace ns_Scaleform_Render_TreeText_NodeData_updateCache {
// src: PC_PDB_2019 0x1423f4580 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    class MemAddressStub;
    class SysAllocPaged;

    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char* file, unsigned int line) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* address, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    template <int> class NewOverrideBase;

    // src: PDB 1.10.155 (operator new and delete by address)
    template <>
    class NewOverrideBase<71>
    {
    public:
        static void* operator new(unsigned __int64 size, MemAddressStub* address)
        {
            AllocInfo info(71, 0, 0);
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(address, size, &info);
        }

        static void operator delete(void* memory, MemAddressStub* address)
        {
            Scaleform_Memory_pGlobalHeap->Free(memory);
        }
    };

    // src: PDB 1.10.155 (members)
    template <class Item>
    struct ListNode
    {
        Item* pPrev;
        Item* pNext;
    };

    namespace Render
    {
        class TreeCacheNode;
        class TreeCacheRoot;
        class Renderer2DImpl;
        class LinearHeap;
        class TreeText;

        namespace ContextImpl
        {
            class Entry;
            class Context;
            struct EntryPage;

            // src: PDB 1.10.155 (slots, members)
            class EntryData
            {
            public:
                virtual ~EntryData();
                virtual EntryData* ConstructCopy(LinearHeap& heap) const;
                virtual void CopyTo(void* data) const;
                virtual void ReleaseNodes() const;
                virtual void Destroy();
                virtual bool PropagateUp(Entry* entry) const;

                unsigned short Type;
                unsigned short Flags;
            };

            // src: PDB 1.10.155 (members, pointer view of the snapshot data)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                EntryPage* pEntryPage;
                SnapshotPage* pOlderSnapshotPage;
                SnapshotPage* pNewerSnapshotPage;
                EntryData* pData[72];

                // the low bit of a data pointer is a mark, not part of the address
                EntryData* GetCleanData(unsigned int index)
                {
                    return (EntryData*)((unsigned __int64)pData[index] & ~(unsigned __int64)1);
                }
            };

            // src: PDB 1.10.155 (members, helpers)
            class Entry
            {
            public:
                uint8_t unknown000[0x10];
                EntryData* pNative;
                TreeCacheNode* pRenderer;
                Entry* pParent;
                uint8_t unknown028[0x10];

                inline const EntryData* GetDisplayDataBase() const;
                TreeCacheNode* GetRenderData() const { return pRenderer; }
                void SetRenderData(TreeCacheNode* cache) { pRenderer = cache; }
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPageBase : public ListNode<EntryPageBase>
            {
                unsigned int UseCount;
                void* pSnapshot;
                SnapshotPage* pSnapshotPage;
                SnapshotPage* pDisplaySnapshotPage;
                SnapshotPage* pTempPage;
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPage : public EntryPageBase
            {
                Entry Entries[72];
            };

            // src: PDB 1.10.155 (members, constructor, GetDisplayData)
            class EntryRef
            {
            public:
                EntryRef(const Entry* entry)
                {
                    // entries live in pages aligned to 4 KB
                    pPage = (EntryPage*)((unsigned __int64)entry & ~(unsigned __int64)0xfff);
                    Index = unsigned(entry - &pPage->Entries[0]);
                }

                EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }

                EntryPage* pPage;
                unsigned int Index;
            };

            const EntryData* Entry::GetDisplayDataBase() const
            {
                return EntryRef(this).GetDisplayData();
            }
        }

        // src: PDB 1.10.155 (base, nested data, helpers)
        class TreeNode : public ContextImpl::Entry
        {
        public:
            // src: PDB 1.10.155 (base, slots, Is3D)
            class NodeData : public ContextImpl::EntryData
            {
            public:
                virtual TreeCacheNode* updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                                   TreeNode* pnode, unsigned short depth) const;
                virtual void CopyGeomData(TreeNode* node, const TreeNode& source);
                virtual TreeNode* CloneCreate(ContextImpl::Context* context) const;
                virtual bool CloneInit(TreeNode* node, ContextImpl::Context* context) const;

                bool Is3D() const { return (Flags & 0x200) != 0; }   // the node's 3D bit
            };

            const NodeData* GetDisplayData() const { return (const NodeData*)GetDisplayDataBase(); }
        };

        // src: PDB 1.10.155 (bases, members, helpers)
        class TreeCacheNode : public ListNode<TreeCacheNode>, public NewOverrideBase<71>
        {
        public:
            virtual ~TreeCacheNode();

            TreeCacheRoot* pRoot;
            TreeNode* pNode;
            Renderer2DImpl* pRenderer2D;
            TreeCacheNode* pParent;
            uint8_t unknown038[0x10];
            unsigned short Depth;
            unsigned short Flags;
            uint8_t unknown04c[0x24];

            unsigned int GetFlags() const { return Flags; }
            TreeNode* GetNode() const { return pNode; }
            const TreeNode::NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
            TreeCacheNode* GetParent() const { return pParent; }

            void UpdateInsertIntoParent(TreeCacheNode*, TreeCacheNode*, const TreeNode::NodeData*, unsigned short);
        };

        // src: PDB 1.10.155 (base, size; its own members are not used here)
        class TreeCacheMeshBase : public TreeCacheNode
        {
        public:
            uint8_t unknown070[0x50];
        };

        // src: PDB 1.10.155 (base, size, constructor; its own members are not used here)
        class TreeCacheText : public TreeCacheMeshBase
        {
        public:
            uint8_t unknown0c0[0xf0];

            TreeCacheText(TreeText* node, Renderer2DImpl* renderer2D, unsigned int flags);
        };

        // src: PDB 1.10.155 (base, nested data)
        class TreeText : public TreeNode
        {
        public:
            // src: PDB 1.10.155 (base, updateCache)
            class NodeData : public TreeNode::NodeData
            {
            public:
                TreeCacheNode* updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                           TreeNode* pnode, unsigned short depth) const override;
            };
        };

        TreeCacheNode* TreeText::NodeData::updateCache(TreeCacheNode* pparent, TreeCacheNode* pinsert,
                                                       TreeNode* pnode, unsigned short depth) const
        {
            TreeCacheText* cache = (TreeCacheText*)pnode->GetRenderData();
            if (!cache)
            {
                // keep visible (0x1) and mask-node (0x20); a mask node is also part of a mask (0x40);
                // take the parent's part-of-mask and scale-9 bits (0x40, 0x80)
                unsigned int nodeFlags = (Flags & 0x21) | ((Flags & 0x20) << 1);
                nodeFlags |= pparent->GetFlags() & 0xc0;

                // the text is 3D when any cache ancestor's node is 3D
                bool in3D = false;
                for (TreeCacheNode* up = pparent; up && !in3D; up = up->GetParent())
                {
                    in3D |= up->GetNodeData()->Is3D();
                }

                cache = new ((MemAddressStub*)pparent)
                    TreeCacheText((TreeText*)pnode, pparent->pRenderer2D, nodeFlags | (in3D ? 0x200 : 0));
                if (!cache)
                {
                    return 0;
                }
                pnode->SetRenderData(cache);
            }

            cache->UpdateInsertIntoParent(pparent, pinsert, this, depth);
            return cache;
        }
    }
}
}   // namespace ns_Scaleform_Render_TreeText_NodeData_updateCache
