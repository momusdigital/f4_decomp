// Functions of Scaleform/gfx/GFx_StaticText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/MemoryHeap.h"
#include "enums/Scaleform_GFx.h"

// @f4 0x1422fe4d0
namespace ns_Scaleform_Render_TextLayout_Builder_dtor {
// src: PC_PDB_2019 0x1422fe4d0
// Releases the four static-buffer arrays the text layout builder owns.


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
namespace Render
{
namespace TextLayout
{
    template <typename T, int N>
    class ArrayStaticBuffPOD
    {
    public:
        ArrayStaticBuffPOD() : m_pAllocator(0), m_uiSize(0), m_pUnused(0), m_pData(m_buffer) {}
        ~ArrayStaticBuffPOD()
        {
            if (m_pData != m_buffer)
                Scaleform_Memory_pGlobalHeap->Free(m_pData);
            m_pData = m_buffer;
            m_uiSize = 0;
        }
    private:
        void* m_pAllocator;
        unsigned __int64 m_uiSize;
        void* m_pUnused;
        T m_buffer[N];
        T* m_pData;
    };

    class Builder
    {
    public:
        ~Builder();
    private:
        char m_param[0x40];
        char m_bounds[0x10];
        char m_clipBox[0x10];
        ArrayStaticBuffPOD<unsigned char, 1024> Data;
        ArrayStaticBuffPOD<void*, 32> Fonts;
        ArrayStaticBuffPOD<void*, 32> Images;
        ArrayStaticBuffPOD<void*, 32> RefCntData;
        void* m_pLastFont;
        float m_fLastScale;
    };
}
}
}

Scaleform::Render::TextLayout::Builder::~Builder()
{
}
}   // namespace ns_Scaleform_Render_TextLayout_Builder_dtor

// @f4 0x1422ff6e0  Scaleform/gfx/GFx_StaticText.cpp:979
namespace ns_Scaleform_GFx_GFx_DefineTextLoader {
// Scaleform::GFx::Resource vftable
extern const void* const Scaleform_GFx_Resource_vftable[];
// Scaleform::GFx::StaticTextDef vftable
extern const void* const Scaleform_GFx_StaticTextDef_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        ArrayDefaultPolicy Policy;
    };

    namespace Render
    {
        template <class T>
        class Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}
            Rect(T l, T t, T r, T b) : x1(l), y1(t), x2(r), y2(b) {}

            T x1, y1, x2, y2;
        };

        template <class T>
        class Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }
            void SetIdentity()
            {
                M[0][0] = 1;
                M[0][1] = 0;
                M[0][2] = 0;
                M[0][3] = 0;
                M[1][0] = 0;
                M[1][1] = 1;
                M[1][2] = 0;
                M[1][3] = 0;
            }

            T M[2][4];
        };
    }

    namespace GFx
    {
        class ResourceLib;
        class LoadProcess;
        class MovieBindProcess;

        enum TagType
        {
            Tag_End
        };

        struct TagInfo
        {
            TagType TagType;
            int TagOffset;
            int TagLength;
            int TagDataOffset;
        };

        template <class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase();

            void LogParse(const char* pfmt, ...) const;
        };

        class Stream : public LogBase<Stream>
        {
        public:
            void Align() { UnusedBits = 0; }
            unsigned short ReadU16()
            {
                Align();
                if ((int)(DataSize - Pos) < 2)
                    PopulateBuffer(2);
                unsigned short val = (unsigned short)(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
                Pos += 2;
                return val;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            void* pLog;
            void* pParseControl;
            unsigned ParseFlags;
            void* pInput;
            unsigned char CurrentByte;
            unsigned char UnusedBits;
            void* FileName[2];
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            unsigned char* pBuffer;
            unsigned BufferSize;
            unsigned char BuiltinBuffer[512];
        };

        class ResourceId
        {
        public:
            enum
            {
                InvalidId = 1 << 18
            };

            ResourceId(unsigned id) : Id(id) {}
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned Id;
        };

        // Stand-in without virtuals: the game's Resource vftable (Scaleform_GFx_Resource_vftable) has no
        // symbol-map name, so the ctor stores it by hand.
        class Resource
        {
        public:
            Resource() : vfptr(Scaleform_GFx_Resource_vftable)
            {
                RefCount.Value = 1;
                pLib = 0;
            }

            void Release();

            const void* const* vfptr;
            AtomicInt<int> RefCount;
            ResourceLib* pLib;
        };

        class CharacterDef : public Resource
        {
        public:
            CharacterDef() : Id(ResourceId::InvalidId) {}

            ResourceId Id;
        };

        class StaticTextDef : public CharacterDef
        {
        public:
            struct TextRecord;

            StaticTextDef() : TextRect((vfptr = Scaleform_GFx_StaticTextDef_vftable, 0.0f), 0, 0, 0), Flags(0) {}

            void* operator new(UPInt size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
            void operator delete(void* p, MemoryHeap* heap);

            void Read(LoadProcess* p, TagType tagType);

            Render::Rect<float> TextRect;
            Render::Matrix2x4<float> MatrixPrimary;
            ArrayLH<TextRecord> TextRecords;
            unsigned char Flags;
        };

        class MovieDataDef
        {
        public:
            class LoadTaskData
            {
            public:
                void AddResource(ResourceId rid, Resource* pres);

                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                MemoryHeap* pHeap;
            };
        };

        struct SWFProcessInfo
        {
            Stream Stream;
            // stand-in for the rest of SWFProcessInfo (PDB: 784 bytes in all)
            UPInt unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
            UPInt unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308;
        };

        class LoaderTask
        {
        public:
            virtual ~LoaderTask();

            int RefCount;
            int ThisTaskId;
            int CurrentState;
            void* pLoadStates;
        };

        class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
        {
        public:
            enum LoadStateType
            {
                LS_LoadingRoot
            };

            Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.Stream; }
            unsigned short ReadU16() { return GetStream()->ReadU16(); }
            MemoryHeap* GetLoadHeap() const { return pLoadData->pHeap; }
            void AddResource(ResourceId rid, Resource* pres)
            {
                if (LoadState == LS_LoadingRoot)
                    pLoadData->AddResource(rid, pres);
            }

            unsigned ParseFlags;
            MovieBindProcess* pBindProcess;
            MovieDataDef::LoadTaskData* pLoadData;
            MovieDataDef* pDataDef_Unsafe;
            void* unk48;
            SWFProcessInfo ProcessInfo;
            void* pJpegTables;
            unsigned LoadFlags;
            unsigned ImportIndex;
            void* pTempBindData;
            unsigned ImportDataCount;
            unsigned ResourceDataCount;
            unsigned FontDataCount;
            void* pImportDataLast;
            void* pImportData;
            void* pResourceData;
            void* pResourceDataLast;
            void* pFontData;
            void* pFontDataLast;
            LoadStateType LoadState;
            void* pTimelineDef;
            ArrayLH<void*> FrameTags[2];
            ArrayLH<void*> InitActionTags;
            unsigned ASInitActionTagsNum;
            Stream* pAltStream;
        };

        // src: PC_PDB_2019 0x1422ff6e0
        void GFx_DefineTextLoader(LoadProcess* p, const TagInfo& tagInfo)
        {
            unsigned short characterId = p->ReadU16();
            Ptr<StaticTextDef> ptextDef = *new (p->GetLoadHeap()) StaticTextDef();
            p->LogParse("TextCharacter, id = %d\n", characterId);
            ptextDef->Read(p, tagInfo.TagType);
            p->AddResource(ResourceId(characterId), ptextDef);
        }
    }
}
}   // namespace ns_Scaleform_GFx_GFx_DefineTextLoader

// @f4 0x1422ffd90  Scaleform/gfx/GFx_StaticText.cpp:899
namespace ns_Scaleform_GFx_StaticTextSnapshotData_HitTestTextNearPos {
// Note: Scaleform_GFx_ClosestPointOnRectangle is a bound helper (kit 2026-12-03.6): faithful port of the library's static ClosestPointOnRectangle, Src/GFx/GFx_StaticText.cpp:834 (SF_MAX_FLOAT written out as 3.402823466e+38F); unions are the library/PDB ones already in the reduced text.
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_StaticText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422ffd90
typedef __int64 ptrdiff_t;
extern "C" float sqrtf(float x);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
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
class   WeakPtrProxy;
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
public:
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
     void    Release() const;
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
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
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Point<T> TopLeft() const       ;
    inline Point<T> TopRight() const      ;
    inline Point<T> BottomLeft() const    ;
    inline Point<T> BottomRight() const   ;
    inline bool Contains(const Point<T> &pt) const    { return ((pt.x<=x2)&&(pt.x>=x1)&&(pt.y<=y2)&&(pt.y>=y1)); }
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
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
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
    inline Matrix2x4&      Invert();
     void		Transform(Point<T>* result, const Point<T>& p) const;
     void     TransformByInverse(Point<T>* result, const Point<T>& p) const;
    inline Point<T>    TransformByInverse(const Point<T>& p) const;
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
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
inline Matrix2x4<T>&      Matrix2x4<T>::Invert()
{
    SetInverse( Matrix2x4<T>(*this) );
    return *this;
}
template<typename T>
inline Point<T> Matrix2x4<T>::TransformByInverse(const Point<T>& p) const
{
    Point<T> pt;
    TransformByInverse(&pt, p);
    return pt;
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
void    Matrix2x4<T>::Transform(Point<T>* result, const Point<T>& p) const
{
    result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
}
template<typename T>
void    Matrix2x4<T>::TransformByInverse(Point<T>* result, const Point<T>& p) const
{
    Matrix2x4<T>(*this).Invert().Transform(result, p);
}
template<typename T>
void    Matrix2x4<T>::SetInverse(const Matrix2x4& m)
{
    T   det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0.0f)
    {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    }
    else
    {
        T   invDet = 1.0f / det;
        M[0][0] =  m.M[1][1] * invDet;
        M[1][1] =  m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;
        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
}
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color()                                                            { }
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
    inline const Color&   operator =  (const Color &c)        { Raw = c.Raw; return *this; }
};
}}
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
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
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
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render {
class TreeNode;
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
template<class V1, class V2>
inline CoordType Distance(const V1& v1, const V2& v2)
{
    CoordType dx = v2.x - v1.x;
    CoordType dy = v2.y - v1.y;
    return sqrtf(dx*dx + dy*dy);
}
inline CoordType PointToSegmentPos(CoordType x1, CoordType y1,
                                   CoordType x2, CoordType y2,
                                   CoordType x,  CoordType y);
template<class Vertex1, class Vertex2>
CoordType PointToSegmentPos(const Vertex1& v1, const Vertex1& v2,
                            const Vertex2& v)
{
    return PointToSegmentPos(v1.x, v1.y, v2.x, v2.y, v.x, v.y);
}
}}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
class   ASMovieRootBase;
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
protected:
    virtual Ptr<Render::TreeNode>   CreateRenderNode(Render::Context& context) const =0;
public:
    virtual const Matrix&   GetMatrix() const;
public:
protected:
    ASMovieRootBase*        pASRoot;
    ResourceId              Id;
    int                     Depth;
    unsigned                CreateFrame;
    union
    {
        InteractiveObject*  pParent;
        DisplayObjectBase*  pParentChar;
    };
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    mutable UInt16          Flags;
};
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem>
{
};
class DisplayObject : public DisplayObjectBase
{
protected:
    mutable Ptr<CharacterHandle>    pNameHandle;
    union
    {
        DisplayObject*              pMaskCharacter;
        DisplayObject*              pMaskOwner;
    };
    struct ScrollRectInfo : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    ScrollRectInfo*                 pScrollRect;
    UInt16                          Flags;
};
}}
namespace Scaleform {
namespace GFx {
class StaticTextDef : public CharacterDef
{
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Highlighter;
struct HighlightInfo : public NewOverrideBase<StatRender_Text_Mem>
{
    enum UnderlineStyle
    {
        Underline_None   = 0,
        Underline_Single = 1,
        Underline_Thick  = 2,
        Underline_Dotted = 3,
        Underline_DottedThick    = 4,
        Underline_DitheredSingle = 5,
        Underline_DitheredThick  = 6
    };
    Color       BackgroundColor;
    Color       TextColor;
    Color       UnderlineColor;
    UByte       Flags;
    HighlightInfo()                  { Reset(); }
    void Reset() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }
};
struct HighlightDesc
{
    UPInt                   StartPos;
    UPInt                   Length;
    SPInt                   Offset;
    UPInt                   AdjStartPos;
    UPInt                   GlyphNum;
    unsigned                Id;
    HighlightInfo           Info;
    HighlightDesc():
        StartPos(Scaleform::UInt64(0xFFFFFFFFFFFFFFFF)),Length(0),Offset(-1),AdjStartPos(0),GlyphNum(0),Id(0) {}
};
class HighlighterPosIterator
{
    const Highlighter*  pManager;
    UPInt               CurAdjStartPos;
    UPInt               NumGlyphs;
    HighlightDesc       CurDesc;
public:
    HighlighterPosIterator() { CurAdjStartPos = NumGlyphs = 0; }
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
};
class LineBuffer
{
public:
    class GlyphEntry
    {
    protected:
        UInt16  Index;
        UInt16  Advance;
        UInt16  LenAndFontSize;
        enum
        {
            Mask_Length     = 0xF,
            Shift_Length    = 12,
            Mask_FontSize   = 0xFFF,
            Shift_FontSize  = 0,
            Flags_NextFormat    = 0x4000,
            Flags_FmtHasFont    = 0x2000,
            Flags_FmtHasColor   = 0x1000,
            Flags_FmtHasImage   = 0x0800,
            Flags_Underline     = 0x0400,
            Flags_InvisibleChar = 0x0200,
            Flags_NewLineChar   = 0x0100,
            Flags_Url           = 0x0080,
            Flags_NegAdvance    = 0x0040,
            Flags_FractionalFontSize = 0x0010,
            Flags_WordWrapSeparator  = 0x0008,
            Flags_ComposStrGlyph = 0x0004,
            Flags_SpaceChar      = 0x0002
        };
        UInt16  Flags;
        bool IsNegAdvance() const { return (Flags & Flags_NegAdvance) != 0; }
    public:
        unsigned GetLength() const   { return (LenAndFontSize >> Shift_Length) & Mask_Length; }
        int  GetAdvance() const { return (!IsNegAdvance()) ? Advance : -(int)(Advance); }
    };
    union FormatDataEntry
    {
        FontHandle*             pFont;
        ImageDesc*              pImage;
        UInt32                  ColorV;
    };
    class GlyphIterator
    {
        GlyphEntry*             pGlyphs;
        GlyphEntry*             pEndGlyphs;
        FormatDataEntry*        pNextFormatData;
        HighlighterPosIterator  HighlighterIter;
        UInt32                  ColorV, OrigColor, UnderlineColor, SelectionColor;
        Ptr<FontHandle>         pFontHandle;
        Ptr<ImageDesc>          pImage;
        HighlightInfo::UnderlineStyle UnderlineStyle;
        unsigned                Delta;
        void UpdateDesc();
    public:
        GlyphIterator(void* pglyphs, unsigned glyphsCount, FormatDataEntry* pfmtData) :
            ColorV(0), OrigColor(0), UnderlineColor(0), SelectionColor(0), UnderlineStyle(HighlightInfo::Underline_None),
            Delta(0)
        {
            pGlyphs         = reinterpret_cast<GlyphEntry*>(pglyphs);
            pEndGlyphs      = pGlyphs + glyphsCount;
            pNextFormatData = pfmtData;
            UpdateDesc();
        }
        bool                IsFinished() const { return !pGlyphs || pGlyphs >= pEndGlyphs; }
        void                operator++();
        GlyphEntry&         GetGlyph() const { return *pGlyphs; }
    };
    struct LineData32
    {
        UInt32                  GlyphsCount;
        UInt32                  TextPos;
        SInt32                  OffsetX, OffsetY;
        UInt32                  Width, Height;
        UInt32                  ParagraphId;
        UInt32                  TextLength;
        UInt16                  ParagraphModId;
        UInt16                  BaseLineOffset;
        SInt16                  Leading;
        static unsigned GetLineStructSize()
        {
            struct _a { UInt32 b; UInt16 a; };
            return sizeof(LineData32) - (sizeof(_a) - (sizeof(UInt32) + sizeof(UInt16)));
        }
        unsigned GetTextPos() const         { return TextPos; }
        unsigned GetNumGlyphs() const       { return GlyphsCount; }
        GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((UByte*)this) + GetLineStructSize()); }
        int  GetWidth() const  { return int(Width);  }
        int  GetOffsetX() const { return OffsetX; }
    };
    struct LineData8
    {
        UInt32  ParagraphId;
        UInt32  TextPosAndLength;
        SInt32  OffsetX, OffsetY;
        UInt16  Width, Height;
        UInt16  ParagraphModId;
        UInt16  BaseLineOffset;
        UInt8   GlyphsCount;
        enum
        {
            Mask_TextPos = 0xFFFFFFu,
            Shift_TextPos = 0,
            Mask_TextLength = 0xFF,
            Shift_TextLength = 24
        };
        static unsigned GetLineStructSize()
        {
            struct _a { UInt32 b; UInt16 a; };
            return sizeof(LineData8) - (sizeof(_a) - (sizeof(UInt32) + sizeof(UInt16)));
        }
        unsigned GetTextPos() const
        {
            unsigned v = (TextPosAndLength >> Shift_TextPos) & Mask_TextPos;
            return (v == Mask_TextPos) ? ~0u : v;
        }
        unsigned GetNumGlyphs() const { return GlyphsCount; }
        GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((UByte*)this) + GetLineStructSize()); }
        int  GetWidth() const  { return int(Width);  }
        int  GetOffsetX() const { return OffsetX; }
    };
    class Line
    {
        UInt32 MemSize;
        enum Flags
        {
            Flags_Data8         = 0x80000000u,
            Flags_Initialized   = 0x40000000u,
            Flags_RightToLeft   = 0x20000000u,
            Mask_MemSize        = 0x07FFFFFFu,
            Shift_MemSize       = 0,
            Mask_Alignment      = 0x3,
            Shift_Alignment     = 27
        };
        union
        {
            LineData32  Data32;
            LineData8   Data8;
        };
    public:
        inline bool IsData8() const  { return (MemSize & Flags_Data8) != 0; }
        unsigned GetTextPos() const      { return (IsData8()) ? Data8.GetTextPos() : Data32.GetTextPos(); }
        unsigned GetNumGlyphs() const      { return (IsData8()) ? Data8.GetNumGlyphs() : Data32.GetNumGlyphs(); }
        GlyphEntry* GetGlyphs() const { return (IsData8()) ? Data8.GetGlyphs() : Data32.GetGlyphs(); }
        FormatDataEntry* GetFormatData() const;
        int  GetWidth() const  { return (IsData8()) ? Data8.GetWidth() : Data32.GetWidth(); }
        int  GetOffsetX() const { return (IsData8()) ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
        GlyphIterator Begin() const { return GlyphIterator(GetGlyphs(), GetNumGlyphs(), GetFormatData()); }
    };
public:
    Line& operator[](unsigned pos)
    {
        return *Lines[pos];
    }
    class Iterator
    {
        LineBuffer*         pLineBuffer;
        const Highlighter*  pHighlight;
        unsigned            CurrentPos;
    public:
        bool IsFinished() const
        {
            return !pLineBuffer || CurrentPos >= pLineBuffer->Lines.GetSize() || (int)CurrentPos < 0;
        }
        Line& operator*() const
        {
            return (*pLineBuffer)[CurrentPos];
        }
    };
    Iterator FindLineAtOffset(const Render::PointF& p);
public:
    ArrayLH<Line*>          Lines;
    LineBufferGeometry      Geom;
};
}}}
namespace Scaleform {
namespace GFx {
class StaticTextCharacter : public DisplayObject
{
    Ptr<StaticTextDef>  pDef;
    Matrix2F            OrigMatrix;
public:
    typedef Render::Text::LineBuffer    LineBuffer;
    LineBuffer      TextGlyphRecords;
};
class StaticTextSnapshotData : public NewOverrideBase<StatMV_Text_Mem>
{
public:
    typedef Render::Text::LineBuffer                LineBuffer;
    int             HitTestTextNearPos(float x, float y, float closedist) const;
private:
    struct CharRef
    {
        Ptr<StaticTextCharacter>    pChar;
        UPInt                       CharCount;
    };
    ArrayLH<CharRef>       StaticTextCharRefs;
};
}}
namespace Scaleform {
namespace GFx {
static
Render::PointF Scaleform_GFx_ClosestPointOnRectangle(const RectF& r, const Render::PointF& p)
{
    const Render::PointF& tl = r.TopLeft();
    const Render::PointF& tr = r.TopRight();
    const Render::PointF& bl = r.BottomLeft();
    const Render::PointF& br = r.BottomRight();
    enum RegionFlags
    {
        Reg_X0 = 0x00,
        Reg_X1 = 0x01,
        Reg_X2 = 0x02,
        Reg_Y0 = 0x00,
        Reg_Y1 = 0x10,
        Reg_Y2 = 0x20,
    };
    UInt32 flags = 0;
    if      (p.x <= tl.x)   flags |= Reg_X0;
    else if (p.x >= tr.x)   flags |= Reg_X2;
    else                    flags |= Reg_X1;
    if      (p.y <= tl.y)   flags |= Reg_Y0;
    else if (p.y >= bl.y)   flags |= Reg_Y2;
    else                    flags |= Reg_Y1;
    float t;
    Render::PointF ret(float(3.402823466e+38F), float(3.402823466e+38F));
    switch (flags)
    {
    case Reg_X0 | Reg_Y0:
        return tl;
    case Reg_X0 | Reg_Y1:
        t = Render::Math2D::PointToSegmentPos(tl, bl, p);
        ret.x = tl.x + (bl.x - tl.x) * t;
        ret.y = tl.y + (bl.y - tl.y) * t;
        return ret;
    case Reg_X0 | Reg_Y2:
        return bl;
    case Reg_X1 | Reg_Y0:
        t = Render::Math2D::PointToSegmentPos(tl, tr, p);
        ret.x = tl.x + (tr.x - tl.x) * t;
        ret.y = tl.y + (tr.y - tl.y) * t;
        return ret;
    case Reg_X1 | Reg_Y1:
        ((void)0);
    case Reg_X1 | Reg_Y2:
        t = Render::Math2D::PointToSegmentPos(bl, br, p);
        ret.x = bl.x + (br.x - bl.x) * t;
        ret.y = bl.y + (br.y - bl.y) * t;
        return ret;
    case Reg_X2 | Reg_Y0:
        return tr;
    case Reg_X2 | Reg_Y1:
        t = Render::Math2D::PointToSegmentPos(tr, br, p);
        ret.x = tr.x + (br.x - tr.x) * t;
        ret.y = tr.y + (br.y - tr.y) * t;
        return ret;
    case Reg_X2 | Reg_Y2:
        return br;
    }
    return ret;
}
int     StaticTextSnapshotData::HitTestTextNearPos(float x, float y, float closedist) const
{
    StaticTextCharacter* pclosestChar = 0;
    float minDist = float(3.402823466e+38F);
    UPInt tempBaseIdx = 0, baseIdx = 0;
    float fixedX = 0, fixedY = 0;
    Render::PointF cpb(x, y);
    for (UPInt i = 0; i < StaticTextCharRefs.GetSize(); i++)
    {
        StaticTextCharacter* pstc = StaticTextCharRefs[i].pChar;
        Render::PointF ip = pstc->GetMatrix().TransformByInverse(cpb);
        const RectF& tf = pstc->TextGlyphRecords.Geom.VisibleRect;
        if (tf.Contains(ip))
        {
            pclosestChar = pstc;
            baseIdx = tempBaseIdx;
            fixedX = ip.x;
            fixedY = ip.y;
            break;
        }
        else
        {
            Render::PointF rp = Scaleform_GFx_ClosestPointOnRectangle(tf, ip);
            float dist2rect = Render::Math2D::Distance(ip, rp);
            if (dist2rect < closedist && dist2rect < minDist)
            {
                pclosestChar = pstc;
                minDist = dist2rect;
                baseIdx = tempBaseIdx;
                fixedX = rp.x;
                fixedY = rp.y;
            }
        }
        tempBaseIdx += StaticTextCharRefs[i].CharCount;
    }
    if (!pclosestChar)
        return -1;
    fixedX -= pclosestChar->TextGlyphRecords.Geom.VisibleRect.x1;
    fixedY -= pclosestChar->TextGlyphRecords.Geom.VisibleRect.y1;
    LineBuffer::Iterator it = pclosestChar->TextGlyphRecords.FindLineAtOffset(Render::PointF(fixedX, fixedY));
    if (!it.IsFinished())
    {
        LineBuffer::Line& line = *it;
        float lineOffX = float(line.GetOffsetX());
        if (fixedX >= lineOffX && fixedX <= lineOffX + float(line.GetWidth()))
        {
            float xoffInLine = fixedX - lineOffX;
            int  xoffset = 0;
            LineBuffer::GlyphIterator git = line.Begin();
            unsigned j = 0;
            for(; !git.IsFinished(); ++git)
            {
                const LineBuffer::GlyphEntry& ge = git.GetGlyph();
                xoffset += ge.GetAdvance();
                if (xoffset > xoffInLine)
                    break;
                j += ge.GetLength();
            }
            return (int)(line.GetTextPos() + j + baseIdx);
        }
    }
    return -1;
}
}}
}   // namespace ns_Scaleform_GFx_StaticTextSnapshotData_HitTestTextNearPos

// @f4 0x142300270  Scaleform/gfx/GFx_StaticText.cpp:737
namespace ns_Scaleform_GFx_StaticTextSnapshotData_IsSelected {
// src: PC_PDB_2019 0x142300270 (Scaleform/GFx/GFx_StaticText.cpp)
// StaticTextSnapshotData::IsSelected: true when any character of [start, end) is highlighted as selected.

namespace Scaleform {
class MemoryHeap;
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual bool ArenaIsEmpty();
    virtual MemoryHeap* CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(UPInt size, const void* info);
    virtual void* Alloc(UPInt size, UPInt align, const void* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
};

// src: Scaleform SDK (Memory)
class Memory
{
public:
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

// src: Scaleform SDK (String: the data pointer carries the heap type in its low two bits)
class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Memory::Free(this);
        }

        UPInt Size;
        volatile long RefCount;
    };

    String();
    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

    union
    {
        DataDesc* pData;
        UPInt HeapTypeBits;
    };
};

namespace Render {
namespace Text {
// src: PC_PDB_2019 (Render::Text::Highlighter)
class Highlighter
{
public:
    bool IsAnyCharSelected(UPInt selectStart, UPInt untilIndex);
};
}
}

namespace GFx {

// src: PC_PDB_2019 (StaticTextCharacter, the highlighter at +0x170)
class StaticTextCharacter
{
public:
    Render::Text::Highlighter* GetHighlighter() const { return pHighlight; }

    char cCharacterData[0x170];
    Render::Text::Highlighter* pHighlight;   // 170
};

// src: PC_PDB_2019 (StaticTextSnapshotData)
class StaticTextSnapshotData
{
public:
    struct CharRef
    {
        StaticTextCharacter* pChar;
        UPInt CharCount;
    };

    bool IsSelected(UPInt start, UPInt end) const;

    CharRef* StaticTextCharRefsData;   // 00 (ArrayLH<CharRef>)
    UPInt StaticTextCharRefsSize;      // 08
    UPInt StaticTextCharRefsPolicy;    // 10
    String SnapshotString;             // 18
};

bool StaticTextSnapshotData::IsSelected(UPInt start, UPInt end) const
{
    String ret;
    UPInt index = 0;
    for (UPInt i = 0; i < StaticTextCharRefsSize; i++)
    {
        Render::Text::Highlighter* phighlighter = StaticTextCharRefsData[i].pChar->GetHighlighter();
        if (phighlighter)
        {
            if ((start >= index && start < index + StaticTextCharRefsData[i].CharCount) || (index >= start && index < end))
            {
                if (phighlighter->IsAnyCharSelected(start - index, end - index))
                    return true;
            }
            index += StaticTextCharRefsData[i].CharCount;
        }
    }
    return false;
}

}
}
}   // namespace ns_Scaleform_GFx_StaticTextSnapshotData_IsSelected

// @f4 0x142300550  Scaleform/gfx/GFx_StaticText.cpp:101
namespace ns_Scaleform_GFx_StaticTextDef_Read {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_StaticText.cpp, StaticTextDef::Read
// src: PC_PDB_2019 0x142300550
// (the game's body has no prevOffY / negative-Y-offset skip that 4.3.28 has; the listing was followed)

namespace Scaleform {

typedef unsigned char  UByte;
typedef unsigned short UInt16;
typedef short          SInt16;
typedef unsigned int   UInt32;
typedef size_t         UPInt;

namespace Render {

template<class T> class __declspec(align(16)) Rect {
public:
    T c[4];
};
typedef Rect<float> RectF;

template<class T> class __declspec(align(16)) Matrix2x4 {
public:
    T M[2][4];
};
typedef Matrix2x4<float> Matrix2F;

class Color {
public:
    UInt32 Raw;
    Color() {}
    Color(const Color& c) { Raw = c.Raw; }
    Color& operator=(const Color& c) { Raw = c.Raw; return *this; }
};

template<class T> struct Point {
    T x, y;
    Point() {}
    Point(const Point<T>& pt) { SetPoint(pt); }
    void SetPoint(T val) { x = y = val; }
    void SetPoint(T x2, T y2) { x = x2; y = y2; }
    void SetPoint(const Point<T>& pt) { SetPoint(pt.x, pt.y); }
    const Point<T>& operator=(const Point<T>& pt) { SetPoint(pt); return *this; }
};
typedef Point<float> PointF;

} // Render

namespace GFx {

enum TagType { Tag_DefineText = 11, Tag_DefineText2 = 33 };

class Resource {
public:
    void AddRef();
    void Release();
};

template<class T> class LogBase {
public:
    void LogParse(const char* pfmt, ...) const;
};

class Stream : public LogBase<Stream>
{
public:
    char     pad0[0x29];
    UByte    UnusedBits;                 // +0x29
    char     pad1[0x4c - 0x2a];
    unsigned Pos;                        // +0x4c
    unsigned DataSize;                   // +0x50
    char     pad2[8];
    UByte*   pBuffer;                    // +0x60

    void Align() { UnusedBits = 0; }
private:
    bool PopulateBuffer(int size);
    bool PopulateBuffer1();
public:
    bool EnsureBufferSize1()
    {
        Align();
        if (((int)DataSize - (int)Pos) < 1)
            return PopulateBuffer1();
        return true;
    }
    bool EnsureBufferSize(int size)
    {
        Align();
        if (((int)DataSize - (int)Pos) < size)
            return PopulateBuffer(size);
        return true;
    }
    UByte ReadU8()
    {
        EnsureBufferSize1();
        return pBuffer[Pos++];
    }
    UInt16 ReadU16()
    {
        EnsureBufferSize(sizeof(UInt16));
        UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos + 1] << 8));
        Pos += sizeof(UInt16);
        return val;
    }
    SInt16 ReadS16() { return (SInt16)ReadU16(); }
    void ReadRect(Render::RectF* pr);
    void ReadMatrix(Render::Matrix2F* pm);
    void ReadRgb(Render::Color* pc);
    void ReadRgba(Render::Color* pc);
};

class ResourceId {
    UInt32 Id;
public:
    explicit ResourceId(UInt32 v) { Id = v; }
    ResourceId(const ResourceId& s) { Id = s.Id; }
};

class ResourceHandle
{
public:
    enum HandleType { RH_Pointer, RH_Index };
protected:
    HandleType HType;
    union
    {
        unsigned  BindIndex;
        Resource* pResource;
    };
public:
    ResourceHandle()
    {
        HType = RH_Pointer;
        pResource = 0;
    }
    ResourceHandle(const ResourceHandle& src)
    {
        HType = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }
    ~ResourceHandle()
    {
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
    }
    ResourceHandle& operator=(const ResourceHandle& src)
    {
        if ((src.HType == RH_Pointer) && src.pResource)
            src.pResource->AddRef();
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
        HType = src.HType;
        pResource = src.pResource;
        return *this;
    }
};

class FontResource;

template<class C> class ResourcePtr : public ResourceHandle
{
public:
    ResourcePtr() : ResourceHandle() {}
    ResourcePtr<C>& operator=(const ResourcePtr<C>& other)
    {
        *((ResourceHandle*)this) = (const ResourceHandle&)other;
        return *this;
    }
    void SetFromHandle(const ResourceHandle& src)
    {
        *((ResourceHandle*)this) = src;
    }
};

struct ArrayDefaultPolicy {};
template<class T, int Stat = 2, class Policy = ArrayDefaultPolicy> class ArrayLH {
public:
    T*    Data;
    UPInt Size;
    UPInt Policy;
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Data[i]; }
};

class StaticTextRecord
{
public:
    class GlyphEntry
    {
    public:
        unsigned GlyphIndex;
        float    GlyphAdvance;
    };

    ArrayLH<GlyphEntry>        Glyphs;
    ResourcePtr<FontResource>  pFont;
    Render::Color              ColorV;
    Render::PointF             Offset;
    float                      TextHeight;
    UInt16                     FontId;

    void  Read(Stream* in, int glyphCount, int glyphBits, int advanceBits);

    float GetCumulativeAdvance() const
    {
        float advance = 0;
        for (UPInt i = 0, glyphCount = Glyphs.GetSize(); i < glyphCount; i++)
            advance += Glyphs[i].GlyphAdvance;
        return advance;
    }
};

class StaticTextRecordList
{
public:
    ArrayLH<StaticTextRecord*> Records;
    StaticTextRecord* AddRecord();
};

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;
    };
};

class LoadProcess
{
public:
    char     pad0[0x38];
    MovieDataDef::LoadTaskData* pLoadData;     // +0x38
    char     pad1[0x50 - 0x40];
    char     ProcessInfoStream[0x418 - 0x50];  // Stream at +0x50
    Stream*  pAltStream;                       // +0x418

    Stream* GetStream() { return !pAltStream ? reinterpret_cast<Stream*>(ProcessInfoStream) : pAltStream; }
    bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) { return pLoadData->GetResourceHandle(phandle, rid); }
};

class CharacterDef
{
public:
    virtual ~CharacterDef();
    char pad[0x18];
};

class StaticTextDef : public CharacterDef
{
public:
    Render::RectF         TextRect;      // +0x20
    Render::Matrix2F      MatrixPriv;    // +0x30
    StaticTextRecordList  TextRecords;   // +0x50
    UByte                 Flags;

    void Read(LoadProcess* p, TagType tagType);
};

void StaticTextDef::Read(LoadProcess* p, TagType tagType)
{
    Stream* in = p->GetStream();

    in->ReadRect(&TextRect);

    in->LogParse("  TextRect = { l: %f, t: %f, r: %f, b: %f }\n",
        (float)TextRect.c[0], (float)TextRect.c[1], (float)TextRect.c[2], (float)TextRect.c[3]);

    in->ReadMatrix(&MatrixPriv);

    in->LogParse("  mat:\n");

    int GlyphBits = in->ReadU8();
    int AdvanceBits = in->ReadU8();

    in->LogParse("begin text records\n");

    bool lastRecordWasStyleChange = false;

    Render::PointF offset;
    Render::Color color;
    float textHeight = 0;
    UInt16 fontId = 0;
    ResourcePtr<FontResource> pfont;

    offset.SetPoint(0.0f);

    for (;;)
    {
        int FirstByte = in->ReadU8();

        if (FirstByte == 0)
        {
            in->LogParse("end text records\n");
            break;
        }

        if (lastRecordWasStyleChange == false)
        {
            lastRecordWasStyleChange = true;

            bool hasFont    = (FirstByte >> 3) & 1;
            bool hasColor   = (FirstByte >> 2) & 1;
            bool hasYOffset = (FirstByte >> 1) & 1;
            bool hasXOffset = (FirstByte >> 0) & 1;

            in->LogParse("  text style change\n");

            if (hasFont)
            {
                fontId = in->ReadU16();
                in->LogParse("  HasFont: font id = %d\n", fontId);
                ResourceHandle hres;
                p->GetResourceHandle(&hres, ResourceId(fontId));
                pfont.SetFromHandle(hres);
            }
            if (hasColor)
            {
                if (tagType == ::Scaleform::GFx::Tag_DefineText)
                {
                    in->ReadRgb(&color);
                }
                else
                {
                    in->ReadRgba(&color);
                }
                in->LogParse("  HasColor\n");
            }
            if (hasXOffset)
            {
                offset.x = in->ReadS16();
                in->LogParse("  XOffset = %g\n", offset.x);
            }
            if (hasYOffset)
            {
                offset.y = in->ReadS16();
                in->LogParse("  YOffset = %g\n", offset.y);
            }
            if (hasFont)
            {
                textHeight = in->ReadU16();
                in->LogParse("  TextHeight = %g\n", textHeight);
            }
        }
        else
        {
            lastRecordWasStyleChange = false;

            int GlyphCount = FirstByte;

            StaticTextRecord* precord = TextRecords.AddRecord();
            if (precord)
            {
                precord->Offset     = offset;
                precord->pFont      = pfont;
                precord->TextHeight = textHeight;
                precord->ColorV     = color;
                precord->FontId     = fontId;
                precord->Read(in, GlyphCount, GlyphBits, AdvanceBits);

                offset.x += precord->GetCumulativeAdvance();
            }

            in->LogParse("  GlyphRecords: count = %d\n", GlyphCount);
        }
    }
}

}}
}   // namespace ns_Scaleform_GFx_StaticTextDef_Read
