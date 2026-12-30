#include "f4_common.h"
#include "Scaleform_GFx_Value.h"

// src: PC_PDB_2019 0x1420f21b0
template <class T>
class NiRect
{
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;

    NiRect(T left, T right, T top, T bottom)
        : m_left(left), m_right(right), m_top(top), m_bottom(bottom)
    {}
    // src: reasoned from the mapping between frame and viewport coordinates
    NiRect OffsetAndScale(T x, T y, T scaleX, T scaleY) const
    {
        return NiRect((m_left + x) * scaleX, (m_right + x) * scaleX,
                      (m_top + y) * scaleY, (m_bottom + y) * scaleY);
    }

};

namespace Scaleform
{
    namespace Render
    {
        // src: reasoned from visible frame coordinates
        template <class T>
        class Rect
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: reasoned from viewport dimensions and default values
        struct Viewport
        {
            int BufferWidth;
            int BufferHeight;
            int Left;
            int Top;
            int Width;
            int Height;
            int ScissorLeft;
            int ScissorTop;
            int ScissorWidth;
            int ScissorHeight;
            unsigned Flags;
            float Scale;
            float AspectRatio;

            // Q14: Group the viewport defaults by field use.
            Viewport()
            {
                BufferWidth = BufferHeight = 0;
                Left = Top = 0;
                Width = Height = 1;
                ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
                Flags = 0;
                Scale = AspectRatio = 1.0f;
            }
        };
    }

    namespace GFx
    {
        // src: reasoned from the movie virtual call slots
        class Movie
        {
            virtual ~Movie();
            virtual void Slot01();
            virtual void Slot02();
            virtual void Slot03();
            virtual void Slot04();
            virtual void Slot05();
            virtual void Slot06();
            virtual void Slot07();
            virtual void Slot08();
            virtual void Slot09();
            virtual void Slot10();
            virtual void Slot11();
            virtual void Slot12();

        public:
            virtual void GetViewport(Render::Viewport* viewport) const;

        private:
            virtual void Slot14();
            virtual void Slot15();
            virtual void Slot16();
            virtual void Slot17();

        public:
            virtual Render::Rect<float> GetVisibleFrameRect() const;
        };

        // src: reasoned from the parent movie access
        class Value::ObjectInterface
        {
            virtual ~ObjectInterface();

        public:
            Movie* pMovie;
        };
    }
}

// src: PC_PDB_2019 0x1420f21b0
class BSGFxDisplayObject
{
public:
    virtual ~BSGFxDisplayObject();

protected:
    Scaleform::GFx::Value displayValue; // src: reasoned from the object interface access
    NiRect<float> GetBounds(const char* relativeTo) const; // src: PC_PDB_2019 0x14210d7e0
};

// src: PC_PDB_2019 0x1420f21b0
class BSGFxShaderFXTarget : public BSGFxDisplayObject
{
    NiRect<float> GetScreenSpaceBounds() const;
};

// src: PC_PDB_2019 0x1420f21b0
NiRect<float> BSGFxShaderFXTarget::GetScreenSpaceBounds() const
{
    NiRect<float> boundsRect = GetBounds("root");
    const Scaleform::GFx::Movie& movie = *displayValue.pObjectInterface->pMovie;
    const Scaleform::Render::Rect<float> visibleFrameRect = movie.GetVisibleFrameRect();
    const float frameWidth = visibleFrameRect.x2 - visibleFrameRect.x1;
    const float frameHeight = visibleFrameRect.y2 - visibleFrameRect.y1;

    Scaleform::Render::Viewport viewPort;
    movie.GetViewport(&viewPort);

    return boundsRect.OffsetAndScale(
            -visibleFrameRect.x1, -visibleFrameRect.y1,
            static_cast<float>(viewPort.Width) / frameWidth, static_cast<float>(viewPort.Height) / frameHeight)
        .OffsetAndScale(
            static_cast<float>(viewPort.Left), static_cast<float>(viewPort.Top),
            1.0f / static_cast<float>(viewPort.BufferWidth), 1.0f / static_cast<float>(viewPort.BufferHeight));
}
