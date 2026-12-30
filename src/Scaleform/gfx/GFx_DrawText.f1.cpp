// Functions of Scaleform/gfx/GFx_DrawText in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1422ec000  Scaleform/gfx/GFx_DrawText.cpp:151
namespace ns_Scaleform_GFx_DrawTextImpl_GetRect {
namespace Scaleform {

class MemoryHeap;

template <class T>
struct Ptr
{
    T* pObject;
};

namespace Render {

template <class T>
class RectData
{
public:
    T x1;
    T y1;
    T x2;
    T y2;

    RectData(T left, T top, T right, T bottom)
        : x1(left)
        , y1(top)
        , x2(right)
        , y2(bottom)
    {
    }
};

template <class T>
class Rect : public RectData<T>
{
public:
    Rect(T left, T top, T right, T bottom)
        : RectData<T>(left, top, right, bottom)
    {
    }
};

class TreeText;

}

namespace GFx {

class DrawTextManager;

class DrawText
{
public:
    virtual ~DrawText();
    uint64_t RefCount;
};

class DrawTextImpl : public DrawText
{
public:
    Ptr<DrawTextManager> pDrawTextCtxt;
    Ptr<Render::TreeText> pTextNode;
    MemoryHeap* pHeap;

    virtual Render::Rect<float> GetRect() const;
};

}
}

extern Scaleform::Render::Rect<float>* Scaleform_Render_TreeText_GetBounds(Scaleform::Render::TreeText* textNode, Scaleform::Render::Rect<float>* outRect);

// src: PC_PDB_2019 0x1422ec000
Scaleform::Render::Rect<float> Scaleform::GFx::DrawTextImpl::GetRect() const
{
    float boundsBuf[4];
    Scaleform::Render::Rect<float>* r = Scaleform_Render_TreeText_GetBounds(pTextNode.pObject, reinterpret_cast<Scaleform::Render::Rect<float>*>(boundsBuf));
    return Scaleform::Render::Rect<float>(r->x1 * 0.05f, r->y1 * 0.05f, r->x2 * 0.05f, r->y2 * 0.05f);
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_GetRect

// @f4 0x1422ed1d0  Scaleform/gfx/GFx_DrawText.cpp:156
namespace ns_Scaleform_GFx_DrawTextImpl_SetMatrix {
extern const float real_41a00000;

namespace Scaleform {

namespace Render {

template <class T>
class Matrix2x4
{
public:
    T& Tx() { return M[0][3]; }
    T& Ty() { return M[1][3]; }
    T M[2][4];
};

class TreeNode
{
public:
    void SetMatrix(const Matrix2x4<float>& m);
};

class TreeText : public TreeNode
{
};

}

namespace GFx {

class DrawTextManager;

class DrawText
{
public:
    virtual void SetMatrix(const Render::Matrix2x4<float>& matrix);
    void* pad08;
};

class DrawTextImpl : public DrawText
{
public:
    virtual void SetMatrix(const Render::Matrix2x4<float>& matrix);

    DrawTextManager* pDrawTextCtxt;    // 0x10
    Render::TreeText* pTextNode;       // 0x18
    void* pHeap;                       // 0x20
};

// src: PC_PDB_2019 0x1422ed1d0
void DrawTextImpl::SetMatrix(const Render::Matrix2x4<float>& matrix)
{
    Render::Matrix2x4<float> m;
    m.M[0][0]=matrix.M[0][0]; m.M[0][1]=matrix.M[0][1]; m.M[0][2]=matrix.M[0][2]; m.M[0][3]=matrix.M[0][3];
    m.M[1][0]=matrix.M[1][0]; m.M[1][1]=matrix.M[1][1]; m.M[1][2]=matrix.M[1][2]; m.M[1][3]=matrix.M[1][3];
    m.Tx() *= real_41a00000;
    m.Ty() *= real_41a00000;
    pTextNode->SetMatrix(m);
}
}
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_SetMatrix

// @f4 0x1422ed280  Scaleform/gfx/GFx_DrawText.cpp:147
struct Object;
struct Object2;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
};

struct Object2
{
    int8_t pad0[24];
    void* m18; // +0x18
    void Scaleform_GFx_DrawTextImpl_SetRect(Object* __restrict apArg2);
};

struct StackObj20
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
};

void Scaleform_Render_TreeText_SetBounds(void*, void*, float) throw();
void Object2::Scaleform_GFx_DrawTextImpl_SetRect(Object* __restrict apArg2)
{
    // /GS: the game's function checks a stack cookie at [rsp + 0x30]: a local array sits below it
    StackObj20 tmp;
    void* value2;
    value2 = (&this->m18)[0];
    (&tmp.m0)[0] = ((&apArg2->m0)[0]) * 2e+01f;
    tmp.m4 = (((&apArg2->m4)[0])) * 2e+01f;
    (&tmp.m8)[0] = ((((&apArg2->m8)[0])) * 2e+01f);
    (&tmp.mc)[0] = (((&apArg2->mc)[0])) * 2e+01f;
    Scaleform_Render_TreeText_SetBounds(value2, &tmp, 2e+01f);
}

// @f4 0x1422ed610  Scaleform/gfx/GFx_DrawText.cpp:968
namespace ns_Scaleform_GFx_DrawTextManager_SetViewport {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422ed610
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
template<class T, class Accessor> class List2
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
class Viewport
{
};
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
};
class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class Color
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4();
    inline Matrix2x4(const Matrix2x4 &m);
    inline Matrix2x4(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
    inline void        SetMatrix(const Matrix2x4 &m);
    inline void        SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
     void     SetIdentity();
     Matrix2x4&  Prepend       (const Matrix2x4& m);
    inline Matrix2x4&  PrependScaling(T scale);
    inline Matrix2x4&  PrependScaling(T sx, T sy);
    inline static Matrix2x4        Scaling(T sx, T sy);
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline Matrix2x4<T>::Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
{
    SetMatrix(v0,v1,v2,v3,v4,v5,v6,v7);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty)
{
    M[0][0] = v0_Sx;
    M[0][1] = v1_ShX;
    M[0][2] = v2_0;
    M[0][3] = v3_Tx;
    M[1][0] = v4_Shy;
    M[1][1] = v5_Sy;
    M[1][2] = v6_0;
    M[1][3] = v7_Ty;
}
template<typename T>
inline Matrix2x4<T>       Matrix2x4<T>::Scaling(T sx, T sy)
{
    return Matrix2x4<T>(sx,  0.0, 0.0, 0.0,
                        0.0, sy,  0.0, 0.0);
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::PrependScaling(T sx, T sy)
{
    return Prepend(Scaling(sx, sy));
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::PrependScaling(T scale)
{
    return PrependScaling(scale, scale);
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
template<typename T>
Matrix2x4<T>&  Matrix2x4<T>::Prepend(const Matrix2x4<T>& m)
{
    Matrix2x4<T> t = *this;
    M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
    M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
    M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
    M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
    M[0][2] = M[1][2] = 0;
    M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
    M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
    return *this;
}
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    void            SetMatrix(const Matrix2F& m);
};
class TreeNodeArray
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
public:
    void SetViewport(const Viewport& vp);
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
    };
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
class DrawTextManager : public RefCountBaseNTS<DrawTextManager, Stat_Default_Mem>, public StateBag
{
protected:
    class DrawTextManagerImpl*  pImpl;
public:
    void SetViewport(const Render::Viewport&);
};
}}
namespace Scaleform { namespace GFx {
using namespace Scaleform::Render;
class DrawTextManagerImpl : public NewOverrideBase<StatMV_Text_Mem>
{
public:
    Ptr<TreeRoot>               pRootNode;
};
void DrawTextManager::SetViewport(const Render::Viewport& vp)
{
    pImpl->pRootNode->SetViewport(vp);
    Render::Matrix2F m;
    m.PrependScaling(0.05f);
    pImpl->pRootNode->SetMatrix(m);
}
}}
}   // namespace ns_Scaleform_GFx_DrawTextManager_SetViewport
