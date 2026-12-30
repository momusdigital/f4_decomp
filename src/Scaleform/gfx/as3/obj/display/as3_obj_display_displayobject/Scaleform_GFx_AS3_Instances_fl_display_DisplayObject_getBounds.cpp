#include "f4_common.h"

// src: PC_PDB_2019 0x14225c040 (function name, parameter names, locals matrix, r, b and params)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructor, SetPoint)
        template <class T>
        class Point
        {
        public:
            Point(T x2, T y2) { SetPoint(x2, y2); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }

            T x;
            T y;
        };

        // src: PDB 1.10.155 (class template Rect and its data base: the four edges, the constructors, SetRect, the assignment, Width, Height)
        template <class T>
        class RectData
        {
        public:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            using RectData<T>::x1;
            using RectData<T>::y1;
            using RectData<T>::x2;
            using RectData<T>::y2;

            explicit Rect(T side) { SetRect(side, side); }
            Rect(const Rect& other) { SetRect(other); }
            Rect(T first, T second, T third, T fourth) { SetRect(first, second, third, fourth); }

            const Rect& operator=(const Rect& other)
            {
                SetRect(other);
                return *this;
            }

            void SetRect(T first, T second, T third, T fourth)
            {
                x1 = first;
                y1 = second;
                x2 = third;
                y2 = fourth;
            }
            void SetRect(T across, T down) { SetRect(0, 0, across, down); }
            void SetRect(const Rect& other) { SetRect(other.x1, other.y1, other.x2, other.y2); }

            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }
        };

        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (class template Matrix2x4, its data base, the constructors, SetMatrix, SetIdentity, SetInverse, Prepend,
        // EncloseTransform, operator*=)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& other) { SetMatrix(other); }

            const Matrix2x4& operator=(const Matrix2x4& other)
            {
                SetMatrix(other);
                return *this;
            }

            const Matrix2x4& operator*=(const Matrix2x4& other) { return Prepend(other); }

            void SetMatrix(const Matrix2x4& other)
            {
                M[0][0] = other.M[0][0];
                M[0][1] = other.M[0][1];
                M[0][2] = other.M[0][2];
                M[0][3] = other.M[0][3];
                M[1][0] = other.M[1][0];
                M[1][1] = other.M[1][1];
                M[1][2] = other.M[1][2];
                M[1][3] = other.M[1][3];
            }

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

            void SetInverse(const Matrix2x4& other);

            Matrix2x4& Prepend(const Matrix2x4& other)
            {
                Matrix2x4 before = *this;
                M[0][0] = before.M[0][0] * other.M[0][0] + before.M[0][1] * other.M[1][0];
                M[1][0] = before.M[1][0] * other.M[0][0] + before.M[1][1] * other.M[1][0];
                M[0][1] = before.M[0][0] * other.M[0][1] + before.M[0][1] * other.M[1][1];
                M[1][1] = before.M[1][0] * other.M[0][1] + before.M[1][1] * other.M[1][1];
                M[0][2] = M[1][2] = 0;
                M[0][3] = before.M[0][0] * other.M[0][3] + before.M[0][1] * other.M[1][3] + before.M[0][3];
                M[1][3] = before.M[1][0] * other.M[0][3] + before.M[1][1] * other.M[1][3] + before.M[1][3];
                return *this;
            }

            void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
        };

        typedef Matrix2x4<float> Matrix2F;

        // src: PDB 1.10.155 (twips to pixels, float and rectangle forms)
        inline float TwipsToPixels(float x) { return x * 0.05f; }

        inline RectF TwipsToPixels(const RectF& x)
        {
            return RectF(TwipsToPixels(x.x1), TwipsToPixels(x.y1), TwipsToPixels(x.x2), TwipsToPixels(x.y2));
        }

        // src: PC_PDB_2019 0x1420cfec0 (function name, parameter name)
        // written after the Scaleform GFx 4.3 source: the inverse of the 2x2 part by the determinant (when the determinant is
        // exactly zero the result is the identity), and the translation carried back through it, negated
        template <class T>
        void Matrix2x4<T>::SetInverse(const Matrix2x4& other)
        {
            T determinant = other.M[0][0] * other.M[1][1] - other.M[0][1] * other.M[1][0];
            if (determinant == 0.0f)
            {
                SetIdentity();
                M[0][3] = -other.M[0][3];
                M[1][3] = -other.M[1][3];
            }
            else
            {
                T inverseDeterminant = 1.0f / determinant;
                M[0][0] = other.M[1][1] * inverseDeterminant;
                M[1][1] = other.M[0][0] * inverseDeterminant;
                M[0][1] = -other.M[0][1] * inverseDeterminant;
                M[1][0] = -other.M[1][0] * inverseDeterminant;

                M[0][3] = -(M[0][0] * other.M[0][3] + M[0][1] * other.M[1][3]);
                M[1][3] = -(M[1][0] * other.M[0][3] + M[1][1] * other.M[1][3]);
            }
        }
    }

    // src: PDB 1.10.155 (class template, member pObject, the pointer access)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class, the virtual slots up to GetRectBounds, GetWorldMatrix)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void CreateRenderNode() = 0;
            virtual const Render::Matrix2F& GetMatrix() const;
            virtual void SetMatrix(const Render::Matrix2F&);
            virtual const void* GetMatrix3D() const;
            virtual void SetMatrix3D(const void*);
            virtual bool GetProjectionMatrix3D(void*, bool) const;
            virtual void SetProjectionMatrix3D(const void*);
            virtual void ClearProjectionMatrix3D();
            virtual bool GetViewMatrix3D(void*, bool) const;
            virtual void SetViewMatrix3D(const void*);
            virtual void ClearViewMatrix3D();
            virtual void UpdateViewAndPerspective();
            virtual void UpdateTransform3D();
            virtual bool Has3D();
            virtual int GetBlendMode() const;
            virtual void SetBlendMode(int);
            virtual float GetRatio() const;
            virtual void SetRatio(float);
            virtual void SetScale9Grid(const Render::RectF&);
            virtual void PropagateScale9GridExists();
            virtual void SetX(double);
            virtual double GetX() const;
            virtual void SetY(double);
            virtual double GetY() const;
            virtual void SetZ(double);
            virtual double GetZ() const;
            virtual void SetXScale(double);
            virtual double GetXScale() const;
            virtual void SetYScale(double);
            virtual double GetYScale() const;
            virtual void SetZScale(double);
            virtual double GetZScale() const;
            virtual void SetRotation(double);
            virtual double GetRotation() const;
            virtual void SetXRotation(double);
            virtual double GetXRotation() const;
            virtual void SetYRotation(double);
            virtual double GetYRotation() const;
            virtual void SetFOV(double);
            virtual double GetFOV() const;
            virtual void SetFocalLength(double);
            virtual double GetFocalLength() const;
            virtual void SetProjectionCenter(Render::Point<float>);
            virtual Render::Point<float> GetProjectionCenter() const;
            virtual void SetWidth(double);
            virtual double GetWidth() const;
            virtual void SetHeight(double);
            virtual double GetHeight() const;
            virtual double GetMouseX() const;
            virtual double GetMouseY() const;
            virtual bool GetAcceptAnimMoves() const;
            virtual bool GetContinueAnimationFlag() const;
            virtual void SetAcceptAnimMoves(bool);
            virtual bool GetCacheAsBitmap() const;
            virtual void SetCacheAsBitmap(bool);
            virtual void SetFilters(const void*);
            virtual const void* GetFilters() const;
            virtual void SetVisible(bool);
            virtual bool GetVisible() const;
            virtual void ForceShutdown();
            virtual Render::RectF GetBounds(const Render::Matrix2F&) const;
            virtual Render::RectF GetRectBounds(const Render::Matrix2F&) const;

            void GetWorldMatrix(Render::Matrix2x4<float>* pmat) const;

            Render::Matrix2F GetWorldMatrix() const
            {
                Render::Matrix2F world;
                GetWorldMatrix(&world);
                return world;
            }
        };

        // src: PDB 1.10.155 (class, base); the members after the base are not used here
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class Class;
            class Value;
            class Multiname;
            class AbsoluteIndex;
            class CheckResult;
            class ASStringNode;

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                }
            }

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots); the collector links before the count are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the pointer access, SetPtr, the assignment from a pointer)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

                SPtr& SetPtr(T* p);
                SPtr& operator=(T* p) { return SetPtr(p); }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing and from a number, the destructor,
            // the kind enumerators, GetKind, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef, GetObject)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                Value() : Flags(0), Bonus() {}
                Value(float number) : Flags(kNumber), Bonus() { value.VNumber = number; }
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                Object* GetObject() const { return value.VS._1.VObj; }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    void* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, the member CurrentDomain is not used here); the members are one gap up to the end of the base
            class VM
            {
            private:
                unsigned char unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, the virtual slots 3 to 11, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname&, const Value&);
                virtual CheckResult GetProperty(const Multiname&, Value&);
                virtual void GetDynamicProperty(AbsoluteIndex, Value&);
                virtual bool HasProperty(const Multiname&, bool);
                virtual void GetDescendants(Instances::fl::XMLList&, const Multiname&);
                virtual CheckResult DeleteProperty(const Multiname&);
                virtual void Call(const Value&, Value&, unsigned int, const Value* const);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname&, Value&, unsigned int, const Value*);
                virtual void AS3Constructor(unsigned int, const Value*);

                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, base, the virtual slot Construct, the members after the base are one gap)
            class Class : public Object
            {
            public:
                virtual void Construct(Value& result, unsigned int argc, const Value* argv, bool extCall);

            private:
                unsigned char unknown040[0x10];
            };

            // src: PDB 1.10.155 (class, base, member RectangleClass); the members between the base and it are one gap
            class ASVM : public VM
            {
            public:
                unsigned char unknown2d0[0xc8];
                SPtr<Class> RectangleClass;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members height, width, x, y)
                    class Rectangle : public fl::Object
                    {
                    public:
                        double height;
                        double width;
                        double x;
                        double y;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, member pDispObj, the method getBounds); the members before the display object are one gap
                    class DisplayObject : public fl::Object
                    {
                    public:
                        void getBounds(SPtr<fl_geom::Rectangle>& result, DisplayObject* targetCoordinateSpace);

                        unsigned char unknown040[0x20];
                        Ptr<GFx::DisplayObject> pDispObj;
                        unsigned char unknown068[8];
                    };

                    // written after the Scaleform GFx 4.3 source: the object's rectangle in the coordinates of another display object (or its
                    // own when none is given or it is the same one): the target's inverse world matrix applied after this object's world
                    // matrix, the display object's rectangle bounds (taken before the transform) enclosed through that matrix, the result in
                    // pixels, and a flash.geom.Rectangle built from x, y, width and height through the VM's Rectangle class
                    void DisplayObject::getBounds(SPtr<fl_geom::Rectangle>& result, DisplayObject* targetCoordinateSpace)
                    {
                        Render::RectF b(0);
                        Render::Matrix2F matrix;

                        if (targetCoordinateSpace && targetCoordinateSpace != this)
                        {
                            matrix.SetInverse(targetCoordinateSpace->pDispObj->GetWorldMatrix());
                            matrix *= pDispObj->GetWorldMatrix();
                        }

                        matrix.EncloseTransform(&b, pDispObj->GetBounds(Render::Matrix2F()));

                        b = Render::TwipsToPixels(b);

                        Value params[] = { Value(b.x1), Value(b.y1), Value(b.Width()), Value(b.Height()) };
                        Value r;
                        static_cast<ASVM&>(GetVM()).RectangleClass->Construct(r, 4, params, true);
                        result = static_cast<fl_geom::Rectangle*>(r.GetObject());
                    }
                }
            }
        }
    }
}
