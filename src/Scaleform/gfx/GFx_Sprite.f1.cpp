// Functions of Scaleform/gfx/GFx_Sprite in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14226b0c0  Scaleform/gfx/GFx_Sprite.cpp:79
namespace ns_Scaleform_GFx_Sprite_ctor {
namespace Scaleform {

template <class T>
class Ptr {
public:
    Ptr() : pObject(0) {}
    explicit Ptr(T* object)
    {
        if (object)
            object->AddRef();
        pObject = object;
    }

private:
    T* pObject;
};

namespace Render {

template <class T>
class Rect;

template <>
class Rect<float> {
public:
    Rect()
    {
        _mm_store_ps(Coordinates, _mm_setzero_ps());
    }

    Rect(const Rect& other)
    {
        Coordinates[Left] = other.Coordinates[Left];
        Coordinates[Top] = other.Coordinates[Top];
        Coordinates[Right] = other.Coordinates[Right];
        Coordinates[Bottom] = other.Coordinates[Bottom];
    }

private:
    enum { Left, Top, Right, Bottom, CoordinateCount };
    __declspec(align(16)) float Coordinates[CoordinateCount];
};

} // namespace Render

namespace GFx {

class ASMovieRootBase;
class CharacterHandle;
class DrawingContext;
class InteractiveObject;
class MovieDefImpl;
class ResourceKey;

class ResourceId {
public:
    ResourceId(const ResourceId& other) : Id(other.Id) {}

private:
    unsigned long Id;
};

class Resource {
public:
    void AddRef();
    virtual ~Resource();
    virtual ResourceKey GetKey();
    virtual unsigned GetResourceTypeCode() const;

    // src: resource type mask and sprite definition type
    enum {
        ResourceTypeMask = 0xFF00,
        ResourceTypeSprite = 0x8400
    };

private:
    unsigned long RefCount;
    void* pLib;
};

class CharacterDef : public Resource {
private:
    unsigned long Id;
};

class TimelineDef : public CharacterDef {};

// Partial declarations for the Scaleform types used by the constructor.
class SpriteDef : public TimelineDef {
public:
    Render::Rect<float> GetScale9Grid() const
    {
        return pScale9Grid ? *pScale9Grid : Render::Rect<float>();
    }

private:
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Render::Rect<float>* pScale9Grid; // src: SpriteDef::GetScale9Grid
};

class DisplayObjectBase {
protected:
    const void* pVTable;
    long RefCount;
    void* pWeakProxy;
    const void* pSecondaryVTable;
    ASMovieRootBase* pASRoot; // src: ActionScript root supplied to the constructor

private:
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned short : 16;

protected:
    unsigned short BaseFlags; // src: DisplayObjectBase::SetSpriteFlag
    unsigned : 32;
};

class DisplayObject : public DisplayObjectBase {
private:
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
};

class InteractiveObject : public DisplayObject {
public:
    MovieDefImpl* GetResourceMovieDef() const
    {
        typedef MovieDefImpl* (*GetMovieDef)(const InteractiveObject*);
        enum { ResourceMovieDefSlot = 66 };
        const void* const* methods = static_cast<const void* const*>(pVTable);
        return reinterpret_cast<GetMovieDef>(methods[ResourceMovieDefSlot])(this);
    }

private:
    InteractiveObject* pPlayNext;
    InteractiveObject* pPlayPrev;
    union {
        InteractiveObject* pPlayNextOpt;
        InteractiveObject* pNextUnloaded;
    };
    InteractiveObject* pPlayPrevOpt;
    MovieDefImpl* pDefImpl;
    unsigned long Flags;
    short TabIndex;
    unsigned short FocusGroupMask;
    unsigned char RollOverCnt;
    void (*pDisplayCallback)();
    void* DisplayCallbackUserPtr;
};

class DisplayObjContainer : public InteractiveObject {
public:
    DisplayObjContainer(MovieDefImpl* pdefImpl, ASMovieRootBase* pr,
                        InteractiveObject* pparent, ResourceId id);

protected:
    void AssignRootNode(bool hasDifferentMovieDef);

private:
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
};

// src: Sprite primary and secondary dispatch tables
extern const void* const Scaleform_GFx_Sprite_vftable_RefCountBaseWeakSupport;
extern const void* const Scaleform_GFx_Sprite_vftable_LogBase;

class Sprite : public DisplayObjContainer {
public:
    Sprite(TimelineDef* pdef, MovieDefImpl* pdefImpl, ASMovieRootBase* pr,
           InteractiveObject* pparent, ResourceId id, bool loadedSeparately);

private:
    // src: sprite flag setters and Scale9Grid initialization
    enum {
        FlagUpdateFrame = 0x01,
        FlagHasLooped = 0x02,
        FlagLoadedSeparately = 0x10,
        FlagPaused = 0x20,
        FlagHasScale9Grid = 0x40,
        BaseFlagSprite = 0x400
    };

    void SetUpdateFrame(bool value)
    {
        Flags = static_cast<unsigned char>(value ? Flags | FlagUpdateFrame : Flags & ~FlagUpdateFrame);
    }

    void SetHasLoopedPriv(bool value)
    {
        Flags = static_cast<unsigned char>(value ? Flags | FlagHasLooped : Flags & ~FlagHasLooped);
    }

    void SetPause(bool value)
    {
        Flags = static_cast<unsigned char>(value ? Flags | FlagPaused : Flags & ~FlagPaused);
    }

    void SetLoadedSeparately(bool value)
    {
        Flags = static_cast<unsigned char>(value ? Flags | FlagLoadedSeparately : Flags & ~FlagLoadedSeparately);
    }

    // Install the sprite dispatch tables before retaining its timeline.
    TimelineDef* InstallSpriteTables(TimelineDef* definition)
    {
        pVTable = &Scaleform_GFx_Sprite_vftable_RefCountBaseWeakSupport;
        pSecondaryVTable = &Scaleform_GFx_Sprite_vftable_LogBase;
        return definition;
    }

    Ptr<TimelineDef> pDef;
    unsigned PlayStatePriv;
    unsigned CurrentFrame;
    Ptr<DrawingContext> pDrawingAPI;
    Ptr<CharacterHandle> pHitAreaHandle;
    Sprite* pHitAreaHolder;
    unsigned char Flags;
    unsigned char FocusEnabled;
    unsigned MouseStatePriv;
};

// src: DisplayObjContainer::SetScale9Grid
void Scaleform_GFx_DisplayObjContainer_SetScale9Grid(DisplayObjContainer* sprite, const Render::Rect<float>& grid);

// src: PC_PDB_2019 0x14226b0c0
Sprite::Sprite(TimelineDef* pdef, MovieDefImpl* pdefImpl, ASMovieRootBase* pr,
               InteractiveObject* pparent, ResourceId id, bool loadedSeparately)
    : DisplayObjContainer(pdefImpl, pr, pparent, id),
      pDef(InstallSpriteTables(pdef)),
      PlayStatePriv(0),
      CurrentFrame(0),
      pDrawingAPI(),
      pHitAreaHandle(),
      pHitAreaHolder(0),
      Flags(0),
      FocusEnabled(0),
      MouseStatePriv(0)
{
    pASRoot = pr;
    if ((pdef->GetResourceTypeCode() & Resource::ResourceTypeMask) == Resource::ResourceTypeSprite) {
        Render::Rect<float> grid(static_cast<SpriteDef*>(pdef)->GetScale9Grid());
        Scaleform_GFx_DisplayObjContainer_SetScale9Grid(this, grid);
        Flags |= FlagHasScale9Grid;
    }

    BaseFlags |= BaseFlagSprite;
    SetUpdateFrame(true);
    SetHasLoopedPriv(false);
    SetPause(false);
    SetLoadedSeparately(loadedSeparately);

    const bool hasDifferentMovieDef =
        pparent && !loadedSeparately && pparent->GetResourceMovieDef() != pdefImpl;
    if (hasDifferentMovieDef || loadedSeparately)
        AssignRootNode(hasDifferentMovieDef);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Sprite_ctor

// @f4 0x14226bdb0  Scaleform/gfx/GFx_Sprite.cpp:249
namespace ns_Scaleform_GFx_Sprite_GetBounds {
// src: PC_PDB_2019 0x14226bdb0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->, conversion)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class T>
        class RectData
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, NoInitType, constructors, operator=, SetRect, IsEmpty, UnionRect, Union, Intersect)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Rect() { SetRect(0, 0, 0, 0); }
            Rect(NoInitType) {}
            Rect(const Rect& other) { SetRect(other); }
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }

            const Rect& operator=(const Rect& other)
            {
                SetRect(other);
                return *this;
            }

            void SetRect(T left, T top, T right, T bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }
            void SetRect(const Rect& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }

            bool IsEmpty() const { return (this->x1 >= this->x2) || (this->y1 >= this->y2); }

            void UnionRect(Rect* pdest, const Rect& r) const
            {
                pdest->x1 = (this->x1 > r.x1) ? r.x1 : this->x1;
                pdest->x2 = (this->x2 > r.x2) ? this->x2 : r.x2;
                pdest->y1 = (this->y1 > r.y1) ? r.y1 : this->y1;
                pdest->y2 = (this->y2 > r.y2) ? this->y2 : r.y2;
            }
            Rect& Union(T left, T top, T right, T bottom)
            {
                Rect ur;
                UnionRect(&ur, Rect(left, top, right, bottom));
                SetRect(ur);
                return *this;
            }
            Rect& Union(const Rect& r) { return Union(r.x1, r.y1, r.x2, r.y2); }

            Rect& Intersect(T left, T top, T right, T bottom);
            Rect& Intersect(const Rect& r) { return Intersect(r.x1, r.y1, r.x2, r.y2); }
        };

        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (EncloseTransform)
        template <>
        class Matrix2x4<float>
        {
        public:
            void EncloseTransform(Rect<float>* pr, const Rect<float>& r) const;

            Rect<float> EncloseTransform(const Rect<float>& r) const
            {
                Rect<float> bounds(Rect<float>::NoInit);
                EncloseTransform(&bounds, r);
                return bounds;
            }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (ComputeBound)
        class DrawingContext
        {
        public:
            void ComputeBound(Render::Rect<float>* pRect) const;
        };

        // src: PDB 1.10.155 (GetBounds)
        class DisplayList
        {
        public:
            Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& transform) const;

            uint8_t unknown000[0x30];
        };

        // src: PDB 1.10.155 (slot 0, members, ScrollRectInfo, HasScrollRect, GetScrollRect)
        class DisplayObject
        {
        public:
            struct ScrollRectInfo
            {
                Render::Rect<double> Rectangle;
            };

            virtual ~DisplayObject();

            bool HasScrollRect() const { return pScrollRect != 0; }
            const Render::Rect<double>* GetScrollRect() const { return (pScrollRect) ? &pScrollRect->Rectangle : 0; }

            uint8_t unknown008[0x78];
            ScrollRectInfo* pScrollRect;
            uint8_t unknown088[0x8];
        };

        // src: PDB 1.10.155 (base, layout)
        class InteractiveObject : public DisplayObject
        {
        public:
            uint8_t unknown090[0x48];
        };

        // src: PDB 1.10.155 (base, members, GetBounds)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& t) const { return mDisplayList.GetBounds(t); }

            DisplayList mDisplayList;
            uint8_t unknown108[0x8];
        };

        // src: PDB 1.10.155 (base, member, GetBounds)
        class Sprite : public DisplayObjContainer
        {
        public:
            virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& transform) const;

            uint8_t unknown110[0x10];
            Ptr<DrawingContext> pDrawingAPI;
        };

        Render::Rect<float> Sprite::GetBounds(const Render::Matrix2x4<float>& transform) const
        {
            Render::Rect<float> r = DisplayObjContainer::GetBounds(transform);

            // the sprite's own drawing adds to the children's bounds
            if (pDrawingAPI)
            {
                Render::Rect<float> drawn;
                pDrawingAPI->ComputeBound(&drawn);
                if (!drawn.IsEmpty())
                {
                    drawn = transform.EncloseTransform(drawn);
                    if (!r.IsEmpty())
                    {
                        r.Union(drawn);
                    }
                    else
                    {
                        r = drawn;
                    }
                }
            }

            // a scroll rectangle clips them
            if (HasScrollRect())
            {
                const Render::Rect<double>& scroll = *GetScrollRect();
                Render::Rect<float> scrollRect(float(scroll.x1), float(scroll.y1), float(scroll.x2), float(scroll.y2));
                r.Intersect(transform.EncloseTransform(scrollRect));
            }
            return r;
        }
    }
}
}   // namespace ns_Scaleform_GFx_Sprite_GetBounds

// @f4 0x14226c070  Scaleform/gfx/GFx_Sprite.cpp:286
namespace ns_Scaleform_GFx_Sprite_GetFocusRect {
// src: PC_PDB_2019 0x14226c070 (function name, class names)
// src: PDB 1.10.155 (local names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class T> class RectData;
        template <class T> class Rect;
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, NoInitType, constructor)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Rect(NoInitType) {}
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity, SetMatrix, operator=, EncloseTransform)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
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

            void SetMatrix(const Matrix2x4& matrix)
            {
                M[0][0] = matrix.M[0][0];
                M[0][1] = matrix.M[0][1];
                M[0][2] = matrix.M[0][2];
                M[0][3] = matrix.M[0][3];
                M[1][0] = matrix.M[1][0];
                M[1][1] = matrix.M[1][1];
                M[1][2] = matrix.M[1][2];
                M[1][3] = matrix.M[1][3];
            }

            const Matrix2x4& operator=(const Matrix2x4& matrix)
            {
                SetMatrix(matrix);
                return *this;
            }

            void EncloseTransform(Rect<float>* pr, const Rect<float>& r) const;

            Rect<float> EncloseTransform(const Rect<float>& r) const
            {
                Rect<float> result(Rect<float>::NoInit);
                EncloseTransform(&result, r);
                return result;
            }
        };
    }

    namespace GFx
    {
        class Sprite;

        // src: PDB 1.10.155 (slots)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual Render::Rect<float> GetBounds(const Render::Matrix2x4<float>& transform) const;
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
        };

        // src: PDB 1.10.155 (slots)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
        };

        // src: PDB 1.10.155 (slots, GetFocusRect)
        class InteractiveObject : public DisplayObject
        {
        public:
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual Render::Rect<float> GetFocusRect() const { return GetBounds(Render::Matrix2x4<float>()); }
            virtual void unknown2f0();
            virtual void unknown2f8();
            virtual void unknown300();
            virtual void unknown308();
            virtual void unknown310();
            virtual void unknown318();
            virtual void unknown320();
            virtual void unknown328();
            virtual void unknown330();
            virtual void unknown338();
            virtual void unknown340();
            virtual void unknown348();
            virtual void unknown350();
            virtual void unknown358();
            virtual void unknown360();
            virtual void unknown368();
            virtual void unknown370();
            virtual void unknown378();
            virtual void unknown380();
            virtual void unknown388();
            virtual void unknown390();
            virtual void unknown398();
            virtual void unknown3a0();
            virtual void unknown3a8();
        };

        // src: PDB 1.10.155 (slots)
        class DisplayObjContainer : public InteractiveObject
        {
        public:
            virtual void unknown3b0();
            virtual void unknown3b8();
            virtual Sprite* GetHitArea() const;
            virtual void unknown3c8();
            virtual void unknown3d0();
            virtual void unknown3d8();
        };

        // src: PDB 1.10.155 (base, GetFocusRect)
        class Sprite : public DisplayObjContainer
        {
        public:
            virtual Render::Rect<float> GetFocusRect() const;
        };

        Render::Rect<float> Sprite::GetFocusRect() const
        {
            // the hit area installed on this sprite gives its focus rectangle, in this sprite's space
            Sprite* hitArea = GetHitArea();
            Render::Matrix2x4<float> thisToHitAreaTransform;

            if (hitArea)
            {
                thisToHitAreaTransform = hitArea->GetMatrix();

                Render::Rect<float> haRect = hitArea->GetFocusRect();
                return thisToHitAreaTransform.EncloseTransform(haRect);
            }
            return DisplayObjContainer::GetFocusRect();
        }
    }
}
}   // namespace ns_Scaleform_GFx_Sprite_GetFocusRect

// @f4 0x14226c370  Scaleform/gfx/GFx_SpriteDef.h:182
namespace ns_Scaleform_GFx_SpriteDef_GetScale9Grid {
namespace Scaleform {
namespace Render {
template <class T> class RectData {
public:
    T x1, y1, x2, y2;
};

template <class T> class __declspec(align(16)) Rect : public RectData<T> {
public:
    Rect() { _mm_store_ps(&this->x1, _mm_setzero_ps()); }
    Rect(const Rect& other) {
        this->x1 = other.x1;
        this->y1 = other.y1;
        this->x2 = other.x2;
        this->y2 = other.y2;
    }
};
}

namespace GFx {
class Scale9Grid {
public:
    Render::Rect<float> Rect;
};

class SpriteDef {
public:
    unsigned char characterAndButtonRecords[80];
    Scale9Grid* pScale9Grid;
    Render::Rect<float> GetScale9Grid() const;
};

// src: PC_PDB_2019 0x14226c370
Render::Rect<float> SpriteDef::GetScale9Grid() const {
    return pScale9Grid ? pScale9Grid->Rect : Render::Rect<float>();
}
}
}
}   // namespace ns_Scaleform_GFx_SpriteDef_GetScale9Grid

// @f4 0x14226d330  Scaleform/gfx/GFx_Sprite.cpp:1566
namespace ns_Scaleform_GFx_Sprite_PointTestLocal {
namespace Scaleform {
namespace Render {
template <class T> class Point { public: T x, y; };
template <class T> struct Rect { T x1, y1, x2, y2; bool Contains(const Point<T>& p) const { return p.x <= x2 && p.x >= x1 && p.y <= y2 && p.y >= y1; } };
typedef Rect<float> RectF;
__declspec(align(16)) struct Matrix2x4 { float M[2][4]; };
}
namespace GFx {
class DisplayObjectBase { public: virtual void b00(); };
class DrawingContext
{
public:
    bool DefPointTestLocal(const Render::Point<float>& pt, bool testShape, const DisplayObjectBase* pinst) const;
};

class DisplayObjContainer : public DisplayObjectBase
{
public:
    virtual void v00_unused();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual bool IsHitTestAvailable() const;   // 0x1d8
    virtual void v60();
    virtual Render::RectF GetBounds(const Render::Matrix2x4& m) const;   // 0x1e8
    virtual bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;

    char pad08[0x6a - 8];
    unsigned char flags6a;      // 0x6a
    char pad6b[0xb8 - 0x6b];
    uint32_t flagsB8;           // 0xb8
    bool FlagB() const { return (flagsB8 >> 11) & 1; }
    char padBC[0x120 - 0xc0];
    DrawingContext* pDrawingAPI;    // 0x120
};

class Sprite : public DisplayObjContainer
{
public:
    virtual bool PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const;
};

// src: PC_PDB_2019 0x14226d330
bool Sprite::PointTestLocal(const Render::Point<float>& pt, unsigned char hitTestMask) const
{
    if (FlagB())
        return false;
    if (!(flags6a & 1))
    {
        Render::Matrix2x4 m = { { { 1, 0, 0, 0 }, { 0, 1, 0, 0 } } };
        if (!GetBounds(m).Contains(pt))
            return false;
    }
    if (hitTestMask & 2)
    {
        if (!IsHitTestAvailable())
            return false;
    }
    if (DisplayObjContainer::PointTestLocal(pt, hitTestMask))
        return true;
    if (pDrawingAPI && pDrawingAPI->DefPointTestLocal(pt, (hitTestMask & 1) != 0, this))
        return true;
    return false;
}
}
}
}   // namespace ns_Scaleform_GFx_Sprite_PointTestLocal
