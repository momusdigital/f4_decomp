// Functions of Scaleform/gfx/GFx_Button in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1422734e0  Scaleform/gfx/GFx_Button.cpp:120
namespace ns_Scaleform_GFx_Button_ctor {
// GFx::Button vftables (DisplayObject part, second part)
extern const void* const Scaleform_GFx_Button_vftable_RefCountBaseWeakSupport[];
extern const void* const Scaleform_GFx_Button_vftable_LogBase[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    template <class T>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    namespace Render
    {
        class TreeContainer;

        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <class T>
        class __declspec(align(16)) Rect : public RectData<T>
        {
        public:
            Rect() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
            Rect(const Rect& r) { this->x1 = r.x1; this->y1 = r.y1; this->x2 = r.x2; this->y2 = r.y2; }
        };
    }

    namespace GFx
    {
        class ASMovieRootBase;
        class MovieDefImpl;
        class InteractiveObject;

        class ResourceId
        {
        public:
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned long Id;
        };

        class Scale9Grid : public Render::Rect<float>
        {
        };

        // stand-in: only the fields reached here
        class ButtonDef
        {
        public:
            Scale9Grid* GetScale9Grid() const { return pScale9Grid; }

            void* unk00[10];
            Scale9Grid* pScale9Grid;
            bool Menu;
        };

        // stand-in: the vftable at 0x18 is stored by hand
        class InteractiveObject
        {
        public:
            enum
            {
                Flag_TrackAsMenu = 0x4000
            };

            InteractiveObject(MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id);
            virtual void vf00();

            void SetTrackAsMenuFlag(bool v)
            {
                if (v)
                    Flags |= Flag_TrackAsMenu;
                else
                    Flags &= ~Flag_TrackAsMenu;
            }

            void* unk08[2];
            const void* const* vfptr18;
            void* unk20[19];
            unsigned long Flags;
            short TabIndex;
            unsigned short FocusGroupMask;
            unsigned char RollOverCnt;
            void* pDisplayCallback;
            void* DisplayCallbackUserPtr;
        };

        // The game's Button vftables (Scaleform_GFx_Button_vftable_RefCountBaseWeakSupport / Scaleform_GFx_Button_vftable_LogBase) have no symbol-map names,
        // so the ctor stores them by hand.
        class __declspec(novtable) Button : public InteractiveObject
        {
        public:
            struct CharToRec;
            struct StateCharacters
            {
                Ptr<Render::TreeContainer> pRenNode;
                ArrayLH<CharToRec> Characters;
            };

            Button(ButtonDef* def, MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot, InteractiveObject* parent, ResourceId id);

            virtual void SetScale9Grid(const Render::Rect<float>& gr);

            ButtonDef* pDef;
            StateCharacters States[4];
            int LastMouseFlags;
            int mMouseFlags;
            int MouseState;
        };

        // src: PC_PDB_2019 0x1422734e0
        Button::Button(ButtonDef* def, MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot, InteractiveObject* parent, ResourceId id)
            : InteractiveObject(pbindingDefImpl, pasRoot, parent, id), pDef((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_Button_vftable_RefCountBaseWeakSupport, vfptr18 = Scaleform_GFx_Button_vftable_LogBase, def))
        {
            LastMouseFlags = 0;
            mMouseFlags = 0;
            MouseState = 0;
            Render::Rect<float> r = def->GetScale9Grid() ? *def->GetScale9Grid() : Render::Rect<float>();
            Button::SetScale9Grid(r);
            SetTrackAsMenuFlag(pDef->Menu);
        }
    }
}
}   // namespace ns_Scaleform_GFx_Button_ctor

// @f4 0x142273bd0  Scaleform/gfx/GFx_Button.cpp:369
namespace ns_Scaleform_GFx_Button_GetBoundsOfRecord {
// src: PC_PDB_2019 0x142273bd0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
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

        // src: PDB 1.10.155 (base, constructors, SetRect, assignment)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            explicit Rect(T value) { SetRect(value, value); }
            Rect(const Rect& other) { SetRect(other); }

            void SetRect(T sizeX, T sizeY) { SetRect(0, 0, sizeX, sizeY); }
            void SetRect(T newX1, T newY1, T newX2, T newY2)
            {
                this->x1 = newX1;
                this->y1 = newY1;
                this->x2 = newX2;
                this->y2 = newY2;
            }
            void SetRect(const Rect& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }

            const Rect& operator=(const Rect& other)
            {
                SetRect(other);
                return *this;
            }
        };

        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity, SetMatrix, Prepend, operators)
        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                this->M[0][0] = 1.0f;
                this->M[0][1] = 0.0f;
                this->M[0][2] = 0.0f;
                this->M[0][3] = 0.0f;
                this->M[1][0] = 0.0f;
                this->M[1][1] = 1.0f;
                this->M[1][2] = 0.0f;
                this->M[1][3] = 0.0f;
            }

            void SetMatrix(const Matrix2x4& other)
            {
                this->M[0][0] = other.M[0][0];
                this->M[0][1] = other.M[0][1];
                this->M[0][2] = other.M[0][2];
                this->M[0][3] = other.M[0][3];
                this->M[1][0] = other.M[1][0];
                this->M[1][1] = other.M[1][1];
                this->M[1][2] = other.M[1][2];
                this->M[1][3] = other.M[1][3];
            }

            // the other transform applies first, then this one
            Matrix2x4& Prepend(const Matrix2x4& other)
            {
                const Matrix2x4 old = *this;
                this->M[0][0] = old.M[0][0] * other.M[0][0] + old.M[0][1] * other.M[1][0];
                this->M[1][0] = old.M[1][0] * other.M[0][0] + old.M[1][1] * other.M[1][0];
                this->M[0][1] = old.M[0][0] * other.M[0][1] + old.M[0][1] * other.M[1][1];
                this->M[1][1] = old.M[1][0] * other.M[0][1] + old.M[1][1] * other.M[1][1];
                this->M[0][2] = this->M[1][2] = 0;
                this->M[0][3] = old.M[0][0] * other.M[0][3] + old.M[0][1] * other.M[1][3] + old.M[0][3];
                this->M[1][3] = old.M[1][0] * other.M[0][3] + old.M[1][1] * other.M[1][3] + old.M[1][3];
                return *this;
            }

            Matrix2x4(const Matrix2x4& other) { SetMatrix(other); }
            const Matrix2x4& operator=(const Matrix2x4& other)
            {
                SetMatrix(other);
                return *this;
            }
            const Matrix2x4& operator*=(const Matrix2x4& other) { return Prepend(other); }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots GetMatrix and GetBounds)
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
            virtual Render::RectF GetBounds(const Render::Matrix2x4<float>& transform) const;
        };

        // src: PDB 1.10.155 (GetBoundsOfRecord)
        class Button
        {
        public:
            Render::RectF GetBoundsOfRecord(const Render::Matrix2x4<float>& transform, DisplayObjectBase* pch) const;
        };

        Render::RectF Button::GetBoundsOfRecord(const Render::Matrix2x4<float>& transform, DisplayObjectBase* pch) const
        {
            // without a character the record has empty bounds
            Render::RectF result(0);
            Render::Matrix2x4<float> m;

            if (pch)
            {
                // the record's bounds in the given space: the character's own matrix comes first
                m = transform;
                m *= pch->GetMatrix();
                result = pch->GetBounds(m);
            }

            return result;
        }
    }
}
}   // namespace ns_Scaleform_GFx_Button_GetBoundsOfRecord

// @f4 0x142273f70  Scaleform/gfx/GFx_Button.cpp:501
namespace ns_Scaleform_GFx_Button_GetFocusRect {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Button.cpp, Button::GetFocusRect;
//      Src/Render/Render_Types2D.h (Rect), Src/Render/Render_Matrix2x4.h (Matrix2x4)
// src: PC_PDB_2019 0x142273f70

namespace Scaleform { namespace Render {

extern __declspec(align(16)) const float xmm_0000000000000000000000003f800000[4];
extern __declspec(align(16)) const float xmm_00000000000000003f80000000000000[4];

template<class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template<>
class __declspec(align(16)) RectData<float>
{
public:
    float x1, y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;

    inline Rect() { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T> &rc) { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b) { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline const Rect<T>& operator = (const Rect<T> &r) { SetRect(r); return *this; }
    inline bool IsNull() const { return (x2 == x1) && (y2 == y1); }
};
typedef Rect<float> RectF;

template<typename T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

template<>
class __declspec(align(16)) Matrix2x4Data<float>
{
public:
    float M[2][4];
};

template<typename T> class Matrix2x4;

template<>
class Matrix2x4<float> : public Matrix2x4Data<float>
{
public:
    inline Matrix2x4()
    {
        _mm_store_ps(&M[0][0], _mm_load_ps(xmm_0000000000000000000000003f800000));
        _mm_store_ps(&M[1][0], _mm_load_ps(xmm_00000000000000003f80000000000000));
    }
};
typedef Matrix2x4<float> Matrix2F;

}

namespace GFx {

class Button
{
public:
    typedef Render::Matrix2F Matrix;
    typedef Render::RectF RectF;
    enum ButtonState
    {
        Up = 0,
        Over = 1,
        Down = 2,
        Hit = 3
    };
    virtual void v00();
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
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual RectF GetBounds(const Matrix &transform) const;
    virtual RectF GetFocusRect() const;
    RectF GetBoundsOfState(const Matrix &transform, ButtonState state) const;
};

Button::RectF Button::GetFocusRect() const
{
    Matrix m;
    RectF tempRect;
    if (!(tempRect = GetBoundsOfState(m, Hit)).IsNull())
        return tempRect;
    else if (!(tempRect = GetBoundsOfState(m, Down)).IsNull())
        return tempRect;
    else if (!(tempRect = GetBoundsOfState(m, Over)).IsNull())
        return tempRect;
    else if (!(tempRect = GetBoundsOfState(m, Up)).IsNull())
        return tempRect;
    return GetBounds(m);
}

}}
}   // namespace ns_Scaleform_GFx_Button_GetFocusRect

// @f4 0x1422740f0  Scaleform/gfx/GFx_Button.cpp:386
namespace ns_Scaleform_GFx_Button_GetRectBounds_DisplayObjectBase {
// src: PC_PDB_2019 0x1422740f0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots, template arguments)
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

        // src: PDB 1.10.155 (base, constructor, SetRect, operator=)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            explicit Rect(float value) { SetRect(value, value); }

            void SetRect(float left, float top, float right, float bottom)
            {
                x1 = left;
                y1 = top;
                x2 = right;
                y2 = bottom;
            }
            void SetRect(float width, float height) { SetRect(0, 0, width, height); }
            void SetRect(const Rect& rect) { SetRect(rect.x1, rect.y1, rect.x2, rect.y2); }

            const Rect& operator=(const Rect& rect)
            {
                SetRect(rect);
                return *this;
            }
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructors, SetIdentity, SetMatrix, Prepend, operator=, operator*=)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& matrix) { SetMatrix(matrix); }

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

            Matrix2x4& Prepend(const Matrix2x4& matrix)
            {
                Matrix2x4 old = *this;
                M[0][0] = old.M[0][0] * matrix.M[0][0] + old.M[0][1] * matrix.M[1][0];
                M[1][0] = old.M[1][0] * matrix.M[0][0] + old.M[1][1] * matrix.M[1][0];
                M[0][1] = old.M[0][0] * matrix.M[0][1] + old.M[0][1] * matrix.M[1][1];
                M[1][1] = old.M[1][0] * matrix.M[0][1] + old.M[1][1] * matrix.M[1][1];
                M[0][2] = M[1][2] = 0;
                M[0][3] = old.M[0][0] * matrix.M[0][3] + old.M[0][1] * matrix.M[1][3] + old.M[0][3];
                M[1][3] = old.M[1][0] * matrix.M[0][3] + old.M[1][1] * matrix.M[1][3] + old.M[1][3];
                return *this;
            }

            const Matrix2x4& operator=(const Matrix2x4& matrix)
            {
                SetMatrix(matrix);
                return *this;
            }

            const Matrix2x4& operator*=(const Matrix2x4& matrix) { return Prepend(matrix); }
        };
    }

    namespace GFx
    {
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
            virtual void unknown1e8();
            virtual Render::Rect<float> GetRectBounds(const Render::Matrix2x4<float>& transform) const;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        class InteractiveObject : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (base, GetRectBounds)
        class Button : public InteractiveObject
        {
        public:
            Render::Rect<float> GetRectBounds(const Render::Matrix2x4<float>& transform, DisplayObjectBase* pch) const;
        };

        Render::Rect<float> Button::GetRectBounds(const Render::Matrix2x4<float>& transform, DisplayObjectBase* pch) const
        {
            // the bounds of one state character, in the given transform
            Render::Rect<float> bounds(0);
            Render::Matrix2x4<float> m;

            if (pch)
            {
                m = transform;
                m *= pch->GetMatrix();
                bounds = pch->GetRectBounds(m);
            }

            return bounds;
        }
    }
}
}   // namespace ns_Scaleform_GFx_Button_GetRectBounds_DisplayObjectBase

// @f4 0x142274400  Scaleform/gfx/GFx_ButtonDef.h:161
namespace ns_Scaleform_GFx_ButtonDef_GetScale9Grid {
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

class ButtonDef {
public:
    unsigned char characterAndButtonRecords[80];
    Scale9Grid* pScale9Grid;
    Render::Rect<float> GetScale9Grid() const;
};

// src: PC_PDB_2019 0x142274400
Render::Rect<float> ButtonDef::GetScale9Grid() const {
    return pScale9Grid ? pScale9Grid->Rect : Render::Rect<float>();
}
}
}
}   // namespace ns_Scaleform_GFx_ButtonDef_GetScale9Grid

// @f4 0x142274a70  Scaleform/gfx/GFx_Button.cpp:293
namespace ns_Scaleform_GFx_Button_PointTestLocal {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Button.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142274a70
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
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
}
namespace Scaleform {
class SysAllocBase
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
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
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
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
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
    inline bool Contains(const Point<T> &pt) const    { return ((pt.x<=x2)&&(pt.x>=x1)&&(pt.y<=y2)&&(pt.y>=y1)); }
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4();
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
void    Matrix2x4<T>::TransformByInverse(Point<T>* result, const Point<T>& p) const
{
    Matrix2x4<T>(*this).Invert().Transform(result, p);
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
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
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
using Render::Matrix3F;
using Render::Matrix4F;
}}
namespace Scaleform { namespace Render {
class FilterSet;
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
struct Scale9Grid : public NewOverrideBase<StatMD_CharDefs_Mem>
{
};
class CharacterDef : public Resource
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class EntryData
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
}}
namespace Scaleform {
namespace GFx {
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::FilterSet;
class AvmDisplayObjBase
{
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    typedef Render::BlendMode           BlendType;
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
    enum FlagMasks
    {
        Mask_Scale9GridExists   = 0x01,
        Mask_TopmostLevel       = 0x02,
        Mask_HitTestNegative    = 0x04,
        Mask_HitTestPositive    = 0x08,
        Mask_HitTest            = Mask_HitTestNegative | Mask_HitTestPositive,
        Mask_Unloaded           = 0x10,
        Mask_JustLoaded         = 0x20,
        Mask_MarkedForRemove    = 0x40,
        Mask_InteractiveObject  = 0x80,
        Mask_ScriptableObject   = 0x100,
        Mask_DisplayObjContainer= 0x200,
        Mask_Sprite             = 0x400,
        Mask_MovieClip          = 0x800,
        Mask_Unloading          = 0x1000,
        Mask_Loaded             = 0x2000,
        Mask_Visible            = 0x4000,
        Mask_IndirectTransform  = 0x8000
    };
    virtual Ptr<Render::TreeNode>   CreateRenderNode(Render::Context& context) const =0;
public:
    virtual const Matrix&   GetMatrix() const;
    virtual void            SetMatrix(const Matrix& m);
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void            SetMatrix3D(const Matrix3F& m);
    virtual bool            GetProjectionMatrix3D(Matrix4F *m, bool bInherit=false) const;
    virtual void            SetProjectionMatrix3D(const Matrix4F& m);
    virtual void            ClearProjectionMatrix3D();
    virtual bool            GetViewMatrix3D(Matrix3F *m, bool bInherit=false) const;
    virtual void            SetViewMatrix3D(const Matrix3F& m);
    virtual void            ClearViewMatrix3D();
    virtual void            UpdateViewAndPerspective();
    virtual void            UpdateTransform3D();
    virtual bool            Has3D() ;
	virtual BlendType       GetBlendMode() const;
	virtual void            SetBlendMode(BlendType blend);
    virtual float           GetRatio() const ;
    virtual void            SetRatio(float)  ;
    bool                    DoesScale9GridExist() const         { return (Flags & Mask_Scale9GridExists) != 0; }
    virtual void            SetScale9Grid(const RectF& rect);
    virtual void            PropagateScale9GridExists() ;
    virtual void            SetX(Double x);
    virtual Double          GetX() const;
    virtual void            SetY(Double y);
    virtual Double          GetY() const;
    virtual void            SetZ(Double yz);
    virtual Double          GetZ() const;
    virtual void            SetXScale(Double xscale);
    virtual Double          GetXScale() const;
    virtual void            SetYScale(Double yscale);
    virtual Double          GetYScale() const;
    virtual void            SetZScale(Double zscale);
    virtual Double          GetZScale() const;
    virtual void            SetRotation(Double rotation);
    virtual Double          GetRotation() const;
    virtual void            SetXRotation(Double xrotation);
    virtual Double          GetXRotation() const;
    virtual void            SetYRotation(Double yrotation);
    virtual Double          GetYRotation() const;
    virtual void            SetFOV(Double fovdeg);
    virtual Double          GetFOV() const;
    virtual void            SetFocalLength(Double focalLength);
    virtual Double          GetFocalLength() const;
    virtual void            SetProjectionCenter(PointF projCenter);
    virtual PointF          GetProjectionCenter() const;
    virtual void            SetWidth(Double width);
    virtual Double          GetWidth() const;
    virtual void            SetHeight(Double height);
    virtual Double          GetHeight() const;
    virtual Double          GetMouseX() const ;
    virtual Double          GetMouseY() const ;
    virtual bool            GetAcceptAnimMoves() const          ;
    virtual bool            GetContinueAnimationFlag() const    ;
    virtual void            SetAcceptAnimMoves(bool accept)     ;
    virtual bool            GetCacheAsBitmap() const;
    virtual void            SetCacheAsBitmap(bool enable);
    virtual void            SetFilters(const FilterSet* filters);
    virtual const FilterSet*GetFilters() const;
    virtual void            SetVisible(bool visible)            ;
    virtual bool            GetVisible() const                  ;
    virtual void            ForceShutdown () ;
    virtual RectF           GetBounds(const Matrix &t) const     ;
    virtual RectF           GetRectBounds(const Matrix &t) const ;
    enum HitTestMask
    {
        HitTest_TestShape       = 1,
        HitTest_IgnoreInvisible = 2
    };
    virtual bool            PointTestLocal(const Render::PointF &pt, UInt8 hitTestMask = 0) const;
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
    UInt16                  ClipDepth;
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
class ExecuteTag
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
public:
    InteractiveObject*  pPlayNext;
    InteractiveObject*  pPlayPrev;
    union
    {
        InteractiveObject* pPlayNextOpt;
        InteractiveObject* pNextUnloaded;
    };
    InteractiveObject*  pPlayPrevOpt;
protected:
    Ptr<MovieDefImpl>               pDefImpl;
    enum FlagMasks
    {
        Mask_NoAdvanceLocal     = 0x000004,
        Mask_NoAdvanceGlobal    = 0x000008,
        Mask_Enabled            = 0x000010,
        Mask_TabEnabled         = 0x000060,
        Mask_FocusRect          = 0x000180,
        Mask_UseHandCursor      = 0x000600,
        Mask_HitTestDisable     = 0x000800,
        Mask_MouseDisabled      = 0x001000,
        Mask_MouseChildrenDisabled= 0x2000,
        Mask_TrackAsMenu        = 0x004000,
        Mask_TabChildrenDisabled= 0x008000,
        Mask_ChangedFlags       = 0x0F0000,
        Mask_ReqPartialAdvance  = 0x100000,
        Mask_OptAdvList         = 0x200000,
        Mask_MarkedToRemoveFromOptAdvList = 0x400000,
        Mask_OptAdvListMarker   = 0x800000,
        Shift_ChangedFlags      = 16
    };
    UInt32      Flags;
    SInt16      TabIndex;
    UInt16      FocusGroupMask;
    UInt8       RollOverCnt;
public:
    bool IsHitTestDisableFlagSet() const      { return (Flags & Mask_HitTestDisable) != 0; }
    void                    (__cdecl *pDisplayCallback)(void*);
    void*                   DisplayCallbackUserPtr;
};
}}
namespace Scaleform { namespace GFx {
class ButtonRecord
{
};
class ButtonDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
class Button : public InteractiveObject
{
public:
    enum ButtonState
    {
        Up,
        Over,
        Down,
        Hit,
        StatesCount
    };
    struct CharToRec
    {
        Ptr<DisplayObjectBase> Char;
        const ButtonRecord*    Record;
    };
    typedef ArrayLH<CharToRec>  StateCharArray;
protected:
    ButtonDef*                          pDef;
    struct StateCharacters
    {
        Ptr<Render::TreeContainer> pRenNode;
        StateCharArray             Characters;
    }                                   States[StatesCount];
public:
    virtual bool            PointTestLocal(const Render::PointF &pt, UInt8 hitTestMask = 0) const;
};
}}
namespace Scaleform { namespace GFx {
bool Button::PointTestLocal(const Render::PointF &pt, UInt8 hitTestMask) const
{
    if (IsHitTestDisableFlagSet())
        return false;
    if ((hitTestMask & HitTest_IgnoreInvisible) && !GetVisible())
        return false;
    if (!DoesScale9GridExist())
    {
        if (!GetBounds(Matrix2F()).Contains(pt))
            return false;
        else if (!(hitTestMask & HitTest_TestShape))
            return true;
    }
    const StateCharArray& chars = States[Hit].Characters;
    for (UPInt i = 0; i < chars.GetSize(); ++i)
    {
        DisplayObjectBase* ch = chars[i].Char;
        if (!ch)
            continue;
        if ((hitTestMask & HitTest_IgnoreInvisible) && !ch->GetVisible())
            continue;
        Matrix2F   m = ch->GetMatrix();
        Render::PointF             p = m.TransformByInverse(pt);
        if (ch->PointTestLocal (p, hitTestMask))
            return true;
    }
    return false;
}
}}
}   // namespace ns_Scaleform_GFx_Button_PointTestLocal

// @f4 0x142274f20  Scaleform/gfx/GFx_Button.cpp:148
namespace ns_Scaleform_GFx_Button_PropagateScale9GridExists {
// src: PC_PDB_2019 0x142274f20 (function name, class names)
// src: PDB 1.10.155 (member and helper names, layouts, base classes, virtual slots, enum values, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (member, conversion)
    template <class T>
    class Ptr
    {
    public:
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        template <class T> class RectData;
        template <class T> class Rect;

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

        // src: PDB 1.10.155 (base, IsEmpty)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            bool IsEmpty() const { return (x1 >= x2) || (y1 >= y2); }
        };
    }

    namespace GFx
    {
        class InteractiveObject;
        class ButtonRecord;

        // src: PDB 1.10.155 (FlagMasks values, slots, member, scale9 grid and kind helpers)
        class DisplayObjectBase
        {
        public:
            enum FlagMasks
            {
                Mask_Scale9GridExists = 1,
                Mask_InteractiveObject = 0x80
            };

            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
            virtual void unknown010();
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
            virtual void PropagateScale9GridExists();

            Render::Rect<float> GetScale9Grid() const;
            bool HasScale9Grid() const { return !GetScale9Grid().IsEmpty(); }

            bool DoesScale9GridExist() const { return (Flags & Mask_Scale9GridExists) != 0; }
            void SetScale9GridExists(bool exists)
            {
                if (exists)
                {
                    Flags |= Mask_Scale9GridExists;
                }
                else
                {
                    Flags &= ~Mask_Scale9GridExists;
                }
            }

            bool IsInteractiveObject() const { return (Flags & Mask_InteractiveObject) != 0; }
            InteractiveObject* CharToInteractiveObject();

            uint8_t unknown008[0x62];
            unsigned short Flags;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        class InteractiveObject : public DisplayObject
        {
        public:
            uint8_t unknown070[0x68];
        };

        inline InteractiveObject* DisplayObjectBase::CharToInteractiveObject()
        {
            return IsInteractiveObject() ? static_cast<InteractiveObject*>(this) : 0;
        }

        // src: PDB 1.10.155 (base, StateCharacters, CharToRec, members, PropagateScale9GridExists)
        class Button : public InteractiveObject
        {
        public:
            struct CharToRec
            {
                Ptr<DisplayObjectBase> Char;
                const ButtonRecord* Record;
            };

            struct StateCharacters
            {
                uint8_t unknown000[0x8];
                ArrayLH<CharToRec, 2, ArrayDefaultPolicy> Characters;
            };

            virtual void PropagateScale9GridExists();

            uint8_t unknown0d8[0x8];
            StateCharacters States[4];
        };

        void Button::PropagateScale9GridExists()
        {
            bool hasGrid = HasScale9Grid();
            // a grid of this button's own stops the clean-up
            if (!DoesScale9GridExist() && hasGrid)
            {
                return;
            }

            for (unsigned __int64 s = 0; s < 4; ++s)
            {
                ArrayLH<CharToRec, 2, ArrayDefaultPolicy>& characters = States[s].Characters;
                for (unsigned __int64 i = 0; i < characters.GetSize(); ++i)
                {
                    DisplayObjectBase* character = characters[i].Char;
                    if (!character)
                    {
                        continue;
                    }
                    InteractiveObject* interactive = character->CharToInteractiveObject();
                    if (interactive)
                    {
                        interactive->SetScale9GridExists(DoesScale9GridExist() || hasGrid);
                        interactive->PropagateScale9GridExists();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_Button_PropagateScale9GridExists

// @f4 0x1422751a0  Scaleform/gfx/GFx_Button.cpp:139
typedef void (*Callback1V)(uint64_t);
extern uint64_t security_cookie;
extern uint64_t Scaleform_GFx_DisplayObjectBase_GetScale9Grid(uint64_t, uint64_t);
extern void Scaleform_GFx_DisplayObjectBase_SetScale9Grid(uint64_t, uint64_t);

void Scaleform_GFx_Button_SetScale9Grid(int64_t *self,float *rect)
{
  bool value1;
  float *scale9Grid;
  uint8_t buffer48 [32];
  uint8_t buffer28 [16];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer48;
  scale9Grid = (float *)Scaleform_GFx_DisplayObjectBase_GetScale9Grid((uint64_t)(self), (uint64_t)(buffer28));
  if ((((*rect == *scale9Grid) && (rect[2] == scale9Grid[2])) && (rect[1] == scale9Grid[1])) &&
     (rect[3] == scale9Grid[3])) {
    value1 = false;
  }
  else {
    value1 = true;
  }
  Scaleform_GFx_DisplayObjectBase_SetScale9Grid((uint64_t)(self), (uint64_t)(rect));
  if ((rect[2] <= *rect) || (rect[3] <= rect[1])) {
    *(uint16_t *)((int64_t)self + 0x6a) = *(uint16_t *)((int64_t)self + 0x6a) & 0xfffe;
  }
  else {
    *(uint16_t *)((int64_t)self + 0x6a) = *(uint16_t *)((int64_t)self + 0x6a) | 1;
  }
  if (value1) {
    ((Callback1V)(*(uint64_t *)(*self + 0xa0)))((uint64_t)(self));
  }
  return;
}
