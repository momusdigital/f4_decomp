#include "f4_common.h"

// src: PC_PDB_2019 0x142300b50 (function name, class names)
// src: PDB 1.10.155 (member, local and helper names, layouts, base classes, enum values)
namespace Scaleform
{
    class MemoryHeap;

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (member)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        class FontCacheHandle;
        // src: PDB 1.10.155 (class)
        class TreeNode
        {
        };

        // src: PDB 1.10.155 (members)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (base, SetRect, assignment)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            void SetRect(const Rect& other)
            {
                this->x1 = other.x1;
                this->y1 = other.y1;
                this->x2 = other.x2;
                this->y2 = other.y2;
            }
            const Rect& operator=(const Rect& other)
            {
                SetRect(other);
                return *this;
            }
        };

        // src: PDB 1.10.155 (members, FlagsType, Clear, SetOptRead, SetAutoFit)
        struct GlyphParam
        {
            enum FlagsType
            {
                OptRead = 1,
                AutoFit = 2
            };

            void Clear()
            {
                pFont = 0;
                GlyphIndex = 0;
                FontSize = 0;
                Flags = 0;
                BlurX = 0;
                BlurY = 0;
                BlurStrength = 0x10;
            }
            void SetOptRead(bool on)
            {
                if (on)
                {
                    Flags |= OptRead;
                }
                else
                {
                    Flags &= ~OptRead;
                }
            }
            void SetAutoFit(bool on)
            {
                if (on)
                {
                    Flags |= AutoFit;
                }
                else
                {
                    Flags &= ~AutoFit;
                }
            }

            FontCacheHandle* pFont;
            unsigned short GlyphIndex;
            unsigned short FontSize;
            unsigned short Flags;
            unsigned short BlurX;
            unsigned short BlurY;
            unsigned short BlurStrength;
        };

        // src: PDB 1.10.155 (members, constructor)
        struct TextFieldParam
        {
            TextFieldParam()
            {
                TextParam.Clear();
                ShadowParam.Clear();
                ShadowColor = 0;
                ShadowOffsetX = 0;
                ShadowOffsetY = 0;
            }

            GlyphParam TextParam;
            GlyphParam ShadowParam;
            unsigned long ShadowColor;
            float ShadowOffsetX;
            float ShadowOffsetY;
        };

        namespace TextLayout
        {
            // src: PDB 1.10.155 (members, constructor, destructor, SetBounds)
            class Builder
            {
            public:
                Builder(MemoryHeap* heap);
                ~Builder();

                void SetBounds(const Rect<float>& rect) { Bounds = rect; }

                TextFieldParam Param;
                Rect<float> Bounds;
                uint8_t unknown050[0x7a0];
            };
        }

        // src: PDB 1.10.155 (base, SetLayout)
        class TreeText : public TreeNode
        {
        public:
            void SetLayout(const TextLayout::Builder& builder);
        };

        namespace Text
        {
            class CompositionStringBase;

            // src: PDB 1.10.155 (members, UpdateGlyphIndices, IsValid, Validate)
            class Highlighter
            {
            public:
                void UpdateGlyphIndices(const CompositionStringBase* composition);
                bool IsValid() const { return Valid; }
                void Validate() { Valid = true; }

                uint8_t unknown000[0x30];
                bool Valid;
                char HasUnderline;
            };

            // src: PDB 1.10.155 (members)
            struct LineBufferGeometry
            {
                uint8_t unknown000[0x10];
                Rect<float> VisibleRect;
                uint8_t unknown020[0x10];
            };

            // src: PDB 1.10.155 (members, CreateVisibleTextLayout)
            class LineBuffer
            {
            public:
                void CreateVisibleTextLayout(TextLayout::Builder& target, const Highlighter* marks,
                                             const TextFieldParam& settings);

                uint8_t unknown000[0x20];
                LineBufferGeometry Geom;
                uint8_t unknown050[0x10];
            };

            // src: PDB 1.10.155 (size)
            struct TextFilter
            {
                uint8_t unknown000[0x50];
            };

            void LoadTextFieldParamFromTextFilter(TextFieldParam& out, const TextFilter& source);
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (member, IsAAForReadability)
        class StaticTextDef
        {
        public:
            // flag bit 0 asks for anti-aliasing tuned for readability
            bool IsAAForReadability() const { return (Flags & 1) != 0; }

            uint8_t unknown000[0x68];
            unsigned char Flags;
        };

        // src: PDB 1.10.155 (GetRenderNode)
        class DisplayObjectBase
        {
        public:
            Render::TreeNode* GetRenderNode() const;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            uint8_t unknown000[0x90];
        };

        // src: PDB 1.10.155 (base, members, HighlightDesc, RecreateVisibleTextLayout)
        class StaticTextCharacter : public DisplayObject
        {
        public:
            // src: PDB 1.10.155 (member, GetManager)
            class HighlightDesc
            {
            public:
                Render::Text::Highlighter& GetManager() { return HighlightManager; }

                Render::Text::Highlighter HighlightManager;
            };

        protected:
            void RecreateVisibleTextLayout();

        public:
            Ptr<StaticTextDef> pDef;
            uint8_t unknown098[0x28];
            Render::Text::LineBuffer TextGlyphRecords;
            Render::Text::TextFilter Filter;
            HighlightDesc* pHighlight;
            unsigned char Flags;
        };

        void StaticTextCharacter::RecreateVisibleTextLayout()
        {
            Render::TreeText* node = static_cast<Render::TreeText*>(GetRenderNode());
            Render::TextLayout::Builder bld(Scaleform_Memory_pGlobalHeap);

            // bring the highlight's glyph indices up to date first
            if (pHighlight && !pHighlight->GetManager().IsValid())
            {
                pHighlight->GetManager().UpdateGlyphIndices(0);
                pHighlight->GetManager().Validate();
            }

            Render::TextFieldParam param;
            Render::Text::LoadTextFieldParamFromTextFilter(param, Filter);
            if (pDef->IsAAForReadability())
            {
                param.TextParam.SetOptRead(true);
                param.TextParam.SetAutoFit(true);
                param.ShadowParam.SetOptRead(true);
                param.ShadowParam.SetAutoFit(true);
            }

            TextGlyphRecords.CreateVisibleTextLayout(bld, pHighlight ? &pHighlight->GetManager() : 0, param);
            bld.SetBounds(TextGlyphRecords.Geom.VisibleRect);
            node->SetLayout(bld);
        }
    }
}
