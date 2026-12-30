#include "f4_common.h"

#define SF_NOVTABLE __declspec(novtable)

// Render::Text::TextFilter vftable (no symbol-map name)
extern const void* const Scaleform_Render_Text_TextFilter_vftable[];
#include <math.h>

namespace Scaleform
{
    typedef unsigned char UByte;
    typedef unsigned __int64 UPInt;
    typedef short SInt16;

    class SF_NOVTABLE RefCountNTSImplCore
    {
    public:
        RefCountNTSImplCore() : RefCount(1) {}
        virtual ~RefCountNTSImplCore();
        // don't copy the refcount
        void operator=(const RefCountNTSImplCore&) {}

        int RefCount;
    };

    class SF_NOVTABLE RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        RefCountNTSImpl() {}
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, StatType>
    {
    public:
        RefCountBaseNTS() {}
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point(T x0, T y0) : x(x0), y(y0) {}
            void SetPoint(T x0, T y0) { x = x0; y = y0; }
            const Point& operator=(const Point& p) { SetPoint(p.x, p.y); return *this; }

            T x, y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                UByte Blue, Green, Red, Alpha;
            };

            Color() {}
            Color(unsigned long raw) { Raw = raw; }
            UByte GetAlpha() const { return Channels.Alpha; }
            Color(UByte r, UByte g, UByte b, UByte a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }
            void SetRGBA(UByte r, UByte g, UByte b, UByte a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        struct BlurFilterParams
        {
            BlurFilterParams() : Mode(0), Passes(1), BlurX(100.0f), BlurY(100.0f), Offset(0.0f, 0.0f), Strength(1.0f)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned Mode;
            unsigned Passes;
            float BlurX, BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];

            bool EqualsAll(const BlurFilterParams& other) const;
        };

        namespace Text
        {
            struct SF_NOVTABLE TextFilter : public RefCountBaseNTS<TextFilter, 74>
            {
                __forceinline TextFilter()
                {
                    *reinterpret_cast<const void* const**>(this) = Scaleform_Render_Text_TextFilter_vftable;
                    SetDefaultShadow();
                }

                void SetDefaultShadow();

                void UpdateShadowOffset()
                {
                    ShadowParams.Offset = Point<float>(cosf(ShadowAngle) * ShadowDistance, sinf(ShadowAngle) * ShadowDistance);
                }

                bool operator==(const TextFilter& f) const
                {
                    return BlurX == f.BlurX && BlurY == f.BlurY && BlurStrength == f.BlurStrength && ShadowParams.EqualsAll(f.ShadowParams) &&
                           ShadowFlags == f.ShadowFlags && ShadowAlpha == f.ShadowAlpha && ShadowAngle == f.ShadowAngle && ShadowDistance == f.ShadowDistance;
                }
                bool operator!=(const TextFilter& f) const { return !(*this == f); }

                float BlurX, BlurY, BlurStrength;
                BlurFilterParams ShadowParams;
                unsigned ShadowFlags;
                float ShadowAngle, ShadowDistance;
                UByte ShadowAlpha;
            };
        }

        namespace Text
        {
            class DocView
            {
            public:
                char Pad[0xe0];
                TextFilter Filter;
            };
        }

        template <class C>
        class Ptr
        {
        public:
            C* operator->() const { return pObject; }
            operator C*() const { return pObject; }

            C* pObject;
        };

        inline float PixelsToTwips(float x) { return x * 20.0f; }

        class ContextImpl
        {
        public:
            class EntryPage;

            class EntryData
            {
            public:
                char Pad[0x90];
            };

            class SnapshotPage
            {
            public:
                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                EntryData* pData[1];
            };

            class Entry
            {
            public:
                EntryPage* GetEntryPage() const;
                const EntryData* getReadOnlyDataBase() const;

            protected:
                EntryData* getWritableData(unsigned changeBits);
                void addToPropagateImpl();
                void AddToPropagate()
                {
                    if (!pPropagateNext)
                        addToPropagateImpl();
                }

                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                Entry* pPropagateNext;
                void* unk30;
            };

            class EntryPage
            {
            public:
                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                SnapshotPage* pSnapshotPage;
                void* unk28;
                void* unk30;
                Entry Entries[1];
            };
        };

        inline ContextImpl::EntryPage* ContextImpl::Entry::GetEntryPage() const
        {
            return (EntryPage*)((UPInt)this & ~(UPInt)0xfff);
        }

        struct EntryRef
        {
            EntryRef(ContextImpl::EntryPage* page, unsigned index) : pPage(page), Index(index) {}
            const ContextImpl::EntryData* Get() const;

            ContextImpl::EntryPage* pPage;
            unsigned Index;
        };

        inline const ContextImpl::EntryData* EntryRef::Get() const
        {
            return pPage->pSnapshotPage->pData[Index];
        }

        inline const ContextImpl::EntryData* ContextImpl::Entry::getReadOnlyDataBase() const
        {
            EntryPage* page = GetEntryPage();
            return EntryRef(page, (unsigned)(this - page->Entries)).Get();
        }

        class TreeNode : public ContextImpl::Entry
        {
        };

        class TreeText : public TreeNode
        {
        public:
            enum
            {
                Change_TextLayout = 0x400
            };

            enum FilterType
            {
                Filter_DropShadow = 1,
                Filter_Blur = 2,
                Filter_Glow = 3
            };

            struct Filter
            {
                unsigned Type;
                union
                {
                    struct
                    {
                        float BlurX, BlurY, Strength;
                    } Blur;
                    struct
                    {
                        float BlurX, BlurY, Strength;
                        unsigned Color;
                        UByte Flags;
                    } Glow;
                    struct
                    {
                        float BlurX, BlurY, Strength;
                        unsigned Color;
                        UByte Flags;
                        float Angle, Distance;
                    } DropShadow;
                };
            };

            class NodeData : public ContextImpl::EntryData
            {
            public:
                enum
                {
                    TextFlags_Dirty = 1
                };

                Ptr<Text::DocView> pDocView;
                void* pLayout;
                UByte TextFlags;
            };

            const NodeData* GetReadOnlyData() const { return static_cast<const NodeData*>(getReadOnlyDataBase()); }
            NodeData* GetWritableData(unsigned changeBits) { return static_cast<NodeData*>(getWritableData(changeBits)); }

            void SetFilters(const Filter* filters, UPInt filtersCnt);
        };

        // src: PC_PDB_2019 0x1423f3280
        void TreeText::SetFilters(const Filter* filters, UPInt filtersCnt)
        {
            const NodeData* pdata = GetReadOnlyData();
            if (pdata->pDocView)
            {
                Text::TextFilter tf;
                for (UPInt i = 0; i < filtersCnt; ++i)
                {
                    switch (filters[i].Type)
                    {
                    case Filter_DropShadow:
                        tf.ShadowFlags = filters[i].DropShadow.Flags;
                        tf.ShadowParams.BlurX = PixelsToTwips(filters[i].DropShadow.BlurX);
                        tf.ShadowParams.BlurY = PixelsToTwips(filters[i].DropShadow.BlurY);
                        tf.ShadowParams.Strength = filters[i].DropShadow.Strength / 100.0f;
                        tf.ShadowAlpha = Color(filters[i].DropShadow.Color).GetAlpha();
                        tf.ShadowAngle = float(filters[i].DropShadow.Angle * 3.14159265358979323846 / 180.0);
                        tf.ShadowDistance = float(SInt16(PixelsToTwips(filters[i].DropShadow.Distance)));
                        tf.ShadowParams.Colors[0] = Color(filters[i].DropShadow.Color);
                        tf.UpdateShadowOffset();
                        break;
                    case Filter_Blur:
                        tf.BlurX = PixelsToTwips(filters[i].Blur.BlurX);
                        tf.BlurY = PixelsToTwips(filters[i].Blur.BlurY);
                        tf.BlurStrength = filters[i].Blur.Strength / 100.0f;
                        break;
                    case Filter_Glow:
                        tf.ShadowFlags = filters[i].Glow.Flags;
                        tf.ShadowParams.BlurX = PixelsToTwips(filters[i].Glow.BlurX);
                        tf.ShadowParams.BlurY = PixelsToTwips(filters[i].Glow.BlurY);
                        tf.ShadowParams.Strength = filters[i].Glow.Strength / 100.0f;
                        tf.ShadowAlpha = Color(filters[i].Glow.Color).GetAlpha();
                        tf.ShadowParams.Colors[0] = Color(filters[i].Glow.Color);
                        tf.ShadowAngle = 0;
                        tf.ShadowDistance = 0;
                        tf.UpdateShadowOffset();
                        break;
                    }
                }
                Text::DocView* pdocView = pdata->pDocView;
                if (pdocView->Filter != tf)
                    pdocView->Filter = tf;
            }
            GetWritableData(Change_TextLayout)->TextFlags |= NodeData::TextFlags_Dirty;
            AddToPropagate();
        }
    }
}
