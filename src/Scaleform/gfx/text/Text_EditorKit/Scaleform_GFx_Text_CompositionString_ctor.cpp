#include "f4_common.h"

// Scaleform::GFx::Text::CompositionString vftable
extern const void* const Scaleform_GFx_Text_CompositionString_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned char UInt8;
    typedef unsigned int UInt32;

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
        virtual void Free(void* p);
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

    class __declspec(novtable) RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class C, int Stat>
    class __declspec(novtable) RefCountBase : public RefCountImpl
    {
    public:
        RefCountBase() {}
    };

    // NOT NATURAL: stands in for the compiler's own vftable store, because the map has no name for CompositionString's
    // vftable (0x142f0f7d0; the unit is built /GR-, so no RTTI names it). With that name the plain class with a virtual
    // destructor (see the notes) gives the same bytes.
    template <class C, int Stat, const void* const* VTable>
    class __declspec(novtable) RefCountBaseVT : public RefCountBase<C, Stat>
    {
    public:
        RefCountBaseVT() { *reinterpret_cast<const void* const**>(this) = VTable; }
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }
        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        namespace Text
        {
            class CompositionString;
        }
    }

    namespace Render
    {
        class Color
        {
        public:
            struct Rgb32
            {
                UInt8 Blue;
                UInt8 Green;
                UInt8 Red;
                UInt8 Alpha;
            };

            Color() {}
            Color(UInt32 raw) : Raw(raw) {}
            Color(const Color& c) { Raw = c.Raw; }
            Color& operator=(const Color& c)
            {
                Raw = c.Raw;
                return *this;
            }
            Color(UInt8 r, UInt8 g, UInt8 b, UInt8 a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                UInt32 Raw;
            };
        };

        namespace Text
        {
            class TextFormat
            {
            public:
                TextFormat(MemoryHeap* pheap);
                ~TextFormat();

                void Release()
                {
                    if (--RefCount == 0)
                        delete this;
                }
                void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

                void* pHeap;
                int RefCount;
                UInt32 pad0c;
                // the rest of the layout is not modelled; scalars, not an array (an array local would be a /GS buffer and
                // the game's frame has no security cookie)
                UPInt p10, p18, p20, p28, p30, p38, p40, p48;
            };

            class Allocator
            {
            public:
                void AddRef() { ++RefCount; }
                MemoryHeap* GetHeap() const { return pHeap; }
                TextFormat* AllocateTextFormat(const TextFormat& srcfmt);

                void* vfptr;
                int RefCount;
                UInt32 pad0c;
                UPInt pad10[4];
                MemoryHeap* pHeap;
            };

            class Paragraph
            {
            public:
                Paragraph(Allocator* pallocator);
                void AppendTermNull(Allocator* pallocator, const TextFormat* pdefTextFmt);

                UPInt data[9];
            };

            class HighlightInfo
            {
            public:
                enum UnderlineStyle
                {
                    Underline_None = 0,
                    Underline_Single = 1,
                    Underline_Thick = 2,
                    Underline_Dotted = 3
                };
                enum
                {
                    Flag_UnderlineStyle = 0x7,
                    Flag_Background = 0x8,
                    Flag_TextColor = 0x10,
                    Flag_UnderlineColor = 0x20
                };

                HighlightInfo() { Reset(); }
                HighlightInfo(UnderlineStyle st)
                {
                    Reset();
                    SetUnderlineStyle(st);
                }
                void Reset()
                {
                    TextColor = 0;
                    UnderlineColor = 0;
                    BackgroundColor = 0;
                    Flags = 0;
                }
                void SetUnderlineStyle(UnderlineStyle st) { Flags = (UInt8)((Flags & ~Flag_UnderlineStyle) | st); }
                void SetBackgroundColor(const Color& c)
                {
                    BackgroundColor = c;
                    Flags |= Flag_Background;
                }
                void SetTextColor(const Color& c)
                {
                    TextColor = c;
                    Flags |= Flag_TextColor;
                }
                void SetUnderlineColor(const Color& c)
                {
                    UnderlineColor = c;
                    Flags |= Flag_UnderlineColor;
                }

                Color BackgroundColor;
                Color TextColor;
                Color UnderlineColor;
                UInt8 Flags;
            };

            struct HighlightDesc
            {
                HighlightDesc() : GlyphNum(0), Offset(0), Id(0) { StartPos = 0; AdjStartPos = 0; Length = 0; }

                UPInt StartPos;
                UPInt Length;
                UPInt AdjStartPos;
                UPInt GlyphNum;
                UPInt Offset;
                unsigned Id;
                HighlightInfo Info;
            };

            class Highlighter
            {
            public:
                HighlightDesc* CreateNewHighlighter(HighlightDesc* pdesc);
            };

            class StyledText
            {
                friend class ::Scaleform::GFx::Text::CompositionString;

            protected:
                Allocator* GetAllocator() const;

            public:
                UPInt pad00[7];
                TextFormat* pDefaultTextFormat;
            };

            class DocView
            {
            public:
                Highlighter* CreateHighlighterManager();
                StyledText* GetStyledText() const { return pDocument; }

                void* vfptr;
                void* pad08;
                StyledText* pDocument;
            };
        }
    }


    namespace GFx
    {
        namespace Text
        {
            using Render::Text::TextFormat;
            using Render::Text::Allocator;
            using Render::Text::Paragraph;
            using Render::Text::HighlightInfo;
            using Render::Text::HighlightDesc;
            using Render::Text::Highlighter;
            using Render::Text::DocView;
            using Render::Color;

            class EditorKit
            {
            public:
                DocView* GetDocument() const { return pDocView; }

                void* vfptr;
                void* pad08;
                DocView* pDocView;
            };

            class IMEStyle
            {
            public:
                enum Category
                {
                    SC_CompositionSegment = 0,
                    SC_ClauseSegment = 1,
                    SC_ConvertedSegment = 2,
                    SC_PhraseLengthAdj = 3,
                    SC_LowConfSegment = 4,
                    SC_MaxNum
                };

                IMEStyle() : PresentStylesMask(0) {}

                void SetElement(Category c, const HighlightInfo& hinfo)
                {
                    HighlightStyles[c] = hinfo;
                    PresentStylesMask |= (UInt8)(1 << c);
                }

                HighlightInfo HighlightStyles[SC_MaxNum];
                UInt8 PresentStylesMask;
            };

            class __declspec(novtable) CompositionString : public RefCountBaseVT<CompositionString, 2, Scaleform_GFx_Text_CompositionString_vftable>
            {
            public:
                CompositionString(EditorKit* const peditorKit);

                DocView* GetDocView() const { return pEditorKit->GetDocument(); }

                Ptr<TextFormat> pDefaultFormat;
                EditorKit* pEditorKit;
                Ptr<Allocator> pAllocator;
                Paragraph String;
                UPInt CursorPos;
                bool HasHighlightingFlag;
                IMEStyle Styles;
                UInt32 HighlightIds[10];
                bool NeedsUpdate;
            };

            // src: PC_PDB_2019 0x1423ec290
            CompositionString::CompositionString(EditorKit* const peditorKit)
                : pEditorKit(peditorKit),
                  pAllocator(peditorKit->GetDocument()->GetStyledText()->GetAllocator()),
                  String(peditorKit->GetDocument()->GetStyledText()->GetAllocator()),
                  CursorPos(0),
                  HasHighlightingFlag(false),
                  NeedsUpdate(false)
            {
                TextFormat fmt(pAllocator->GetHeap());
                const TextFormat* pdefFmt = peditorKit->GetDocument()->GetStyledText()->pDefaultTextFormat;
                pDefaultFormat = pAllocator->AllocateTextFormat(pdefFmt ? *pdefFmt : fmt);
                String.AppendTermNull(pAllocator.GetPtr(), pDefaultFormat.GetPtr());

                Highlighter* phighlighter = GetDocView()->CreateHighlighterManager();
                for (unsigned i = 0; i < 10; ++i)
                {
                    HighlightDesc desc;
                    HighlightDesc* pdesc = phighlighter->CreateNewHighlighter(&desc);
                    HighlightIds[i] = pdesc->Id;
                }

                IMEStyle s;
                s.SetElement(IMEStyle::SC_CompositionSegment, HighlightInfo(HighlightInfo::Underline_Dotted));
                s.SetElement(IMEStyle::SC_ClauseSegment, HighlightInfo(HighlightInfo::Underline_Thick));
                s.SetElement(IMEStyle::SC_ConvertedSegment, HighlightInfo(HighlightInfo::Underline_Single));
                HighlightInfo plainfmt;
                plainfmt.SetBackgroundColor(0xFF000000u);
                plainfmt.SetTextColor(0xFFFFFFFFu);
                s.SetElement(IMEStyle::SC_PhraseLengthAdj, plainfmt);
                HighlightInfo lowconf(HighlightInfo::Underline_Single);
                Color green(0, 255, 0, 0);
                lowconf.SetUnderlineColor(green);
                s.SetElement(IMEStyle::SC_LowConfSegment, lowconf);
                Styles = s;
            }
        }
    }
}
