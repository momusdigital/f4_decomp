#include "f4_common.h"

#define SF_NOVTABLE __declspec(novtable)

// Render::Text::TextFilter vftable (no symbol-map name)
extern const void* const Scaleform_Render_Text_TextFilter_vftable[];
// 100.0f (no symbol-map name)
extern const float real_42c80000;
// 1.0f (no symbol-map name)
extern const float real_3f800000;

namespace Scaleform
{
    typedef unsigned char UByte;

    class SF_NOVTABLE RefCountNTSImplCore
    {
    public:
        RefCountNTSImplCore() : RefCount(1) {}
        virtual ~RefCountNTSImplCore();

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

                float BlurX, BlurY, BlurStrength;
                BlurFilterParams ShadowParams;
                unsigned ShadowFlags;
                float ShadowAngle, ShadowDistance;
                UByte ShadowAlpha;
            };
        }

        namespace TreeText
        {
            struct Filter
            {
                void InitByDefaultValues();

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

            // src: PC_PDB_2019 0x1423f28c0
            void Filter::InitByDefaultValues()
            {
                Text::TextFilter tf;
                DropShadow.BlurX = tf.BlurX;
                DropShadow.BlurY = tf.BlurY;
                DropShadow.Strength = tf.BlurStrength * 100.0f;
                DropShadow.Flags = UByte(tf.ShadowFlags | 0x80);
                DropShadow.Color = (tf.ShadowParams.Colors[0].Raw & 0xFFFFFF) | (unsigned(tf.ShadowAlpha) << 24);
                DropShadow.Angle = tf.ShadowAngle / 10.0f;
                DropShadow.Distance = tf.ShadowDistance * 0.05f;
            }
        }
    }
}
