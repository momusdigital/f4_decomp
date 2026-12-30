// Functions of Scaleform/render/Render_HAL in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142335e50  Scaleform/render/Render_HAL.cpp:502
namespace Scaleform
{
class String
{
public:
    void* pData;
    String(const char* pdata);
    String(const String& src);
    ~String();
};

namespace Render
{
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template <class T>
class Rect : public RectData<T>
{
public:
    Rect() {}
    Rect(T a, T b, T c, T d) { this->x1 = a; this->y1 = b; this->x2 = c; this->y2 = d; }
};

struct Color
{
    union
    {
        uint32_t Raw;
        struct
        {
            uint8_t Blue;
            uint8_t Green;
            uint8_t Red;
            uint8_t Alpha;
        } Channels;
    };

    Color() {}
    Color(const Color& c) { Raw = c.Raw; }
    Color(uint32_t c) { Raw = c; }
    uint8_t GetAlpha() const { return Channels.Alpha; }
};

class Viewport
{
public:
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
    uint32_t Flags;

    Viewport() {}

    template <class T>
    bool GetClippedRect(Rect<T>* prect, bool orient = false) const;
};

template <class T>
class ListNode
{
public:
    T* pPrev;
    T* pNext;
    void RemoveNode() { pPrev->pNext = pNext; pNext->pPrev = pPrev; }
};

class BeginDisplayData : public ListNode<BeginDisplayData>
{
public:
    Color BackgroundColor;
    Viewport VP;
};

enum BlendMode
{
    Blend_None = 0
};

class MatrixState
{
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual Viewport GetViewport(const Viewport& vp) const = 0;
};

enum EventType
{
    Event_BeginDisplay = 4
};

class RenderEvent
{
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void Begin(String name) = 0;
};

class HAL
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void beginScene();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void clearSolidRectangle(const Rect<int>& r, Color color, bool blend);
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual RenderEvent& GetEvent(EventType eventType);
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();

    uint8_t pad08[0x08];
    uint32_t HALState;
    uint8_t pad14[0x14];
    MatrixState* Matrices;
    uint8_t pad30[0x1F0];
    struct HALBlendState
    {
        BlendMode Mode;
        bool SourceAc;
        bool ForceAc;
    };
    HALBlendState CurrentBlendState;
    uint8_t pad228[0x88];
    struct ListAllocBase
    {
        struct NodeType { NodeType* pNext; };
        uint8_t pad00[0x18];
        NodeType* FirstEmptySlot;
        void Free(BeginDisplayData* ptr)
        {
            ((NodeType*)ptr)->pNext = FirstEmptySlot;
            FirstEmptySlot = (NodeType*)ptr;
        }
    };
    ListAllocBase BeginDisplayDataList;
    uint8_t pad2D0[0x20];
    Viewport VP;
    Rect<int> ViewRect;

    void applyBlendMode(BlendMode mode, bool sourceAc = false, bool forceAc = false);
    void applyBlendMode(const HALBlendState& state)
    {
        applyBlendMode(state.Mode, state.SourceAc, state.ForceAc);
    }
    virtual void beginDisplay(BeginDisplayData* data);
};

// src: PC_PDB_2019 0x142335e50
void HAL::beginDisplay(BeginDisplayData* data)
{
    if (!(HALState & 2))
        return;
    GetEvent(Event_BeginDisplay).Begin("Scaleform::Render::HAL::beginDisplay");
    HALState |= 8;

    Color backgroundColor(data->BackgroundColor);
    BeginDisplayDataList.Free(data);

    if (!(HALState & 4))
    {
        beginScene();
        HALState |= 0x400;
    }

    applyBlendMode(CurrentBlendState);
        unk290();

        const Viewport& vp = data->VP;
    VP = Matrices->GetViewport(vp);
        if (VP.GetClippedRect(&ViewRect, false))
            HALState |= 0x20;
        else
            HALState &= ~0x20;

        unk88();

        if (backgroundColor.GetAlpha() > 0 && !(vp.Flags & 0x200))
        {
            clearSolidRectangle(Rect<int>(0, 0, vp.Width, vp.Height), backgroundColor, true);
        }
}
} // namespace Render
} // namespace Scaleform
