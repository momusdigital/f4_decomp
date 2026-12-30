// Functions of Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142415380  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:92
// src: PC_PDB_2019 0x142415380 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    class String;

    namespace Render
    {
        // src: PDB 1.10.155 (PixelsToTwips<double>)
        template <class Type>
        inline Type PixelsToTwips(Type pixels)
        {
            return pixels * 20;
        }

        // src: PDB 1.10.155 (members, constructors, SetPoint)
        template <class Type>
        class Point
        {
        public:
            Point() {}
            Point(const Point& other) : x(other.x), y(other.y) {}

            void SetPoint(Type newX, Type newY)
            {
                x = newX;
                y = newY;
            }

            Type x;
            Type y;
        };

        // src: PDB 1.10.155 (member, base)
        template <class Type>
        class Matrix2x4Data
        {
        public:
            Type M[2][4];
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity, Transform)
        template <class Type>
        class Matrix2x4 : public Matrix2x4Data<Type>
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

            void Transform(Point<Type>* out, const Point<Type>& in) const
            {
                out->x = this->M[0][0] * in.x + this->M[0][1] * in.y + this->M[0][3];
                out->y = this->M[1][0] * in.x + this->M[1][1] * in.y + this->M[1][3];
            }
        };
    }

    namespace GFx
    {
        class InteractiveObject;
        class EventId;
        class AvmInteractiveObjBase;
        class AvmSpriteBase;
        class AvmButtonBase;
        class AvmTextFieldBase;
        class AvmDisplayObjContainerBase;
        class DisplayObject;

        // src: PDB 1.10.155 (member, GetMainContainer, GetTopMostEntity)
        class MovieImpl
        {
        public:
            InteractiveObject* GetMainContainer() const { return pMainMovie; }
            InteractiveObject* GetTopMostEntity(const Render::Point<float>& point, unsigned int controller, bool everything,
                                                const InteractiveObject* skip);

            uint8_t unknown000[0x50];
            InteractiveObject* pMainMovie;
        };

        // src: PDB 1.10.155 (member, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        // src: PDB 1.10.155 (slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
            virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
            virtual AvmButtonBase* ToAvmButttonBase() = 0;
            virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
            virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
            virtual const char* GetAbsolutePath(String* path) const = 0;
            virtual bool HasEventHandler(const EventId& eventId) const = 0;
            virtual bool OnEvent(const EventId& eventId) = 0;
            virtual void OnEventLoad() = 0;
            virtual void OnEventUnload() = 0;
            virtual bool OnUnloading(bool canRemove) = 0;
        };

        // src: PDB 1.10.155 (slot 0)
        class AvmInteractiveObjBase
        {
        public:
            virtual ~AvmInteractiveObjBase();
        };

        // src: PDB 1.10.155 (members, GetAvmObjImpl, GetWorldMatrix)
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();

            // the AVM object sits AvmObjOffset 32-bit words after the display object
            AvmDisplayObjBase* GetAvmObjImpl() { return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset); }
            void GetWorldMatrix(Render::Matrix2x4<float>* matrix) const;

            uint8_t unknown008[0x65];
            unsigned char AvmObjOffset;
            uint8_t unknown06e[0x2];
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        class InteractiveObject : public DisplayObject
        {
        };

        namespace AS3
        {
            template <int> class RefCountCollector;
            template <int> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, members, States, AddRef, Release and their helpers)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                enum States
                {
                    State_InUse = 0
                };

                virtual void ForEachChild_GC(RefCountCollector<328>* collector,
                                             void (*visit)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void Increment() const { ++RefCount; }
                unsigned int Decrement() const { return --RefCount; }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                void SetState(States state) const { RefCount = (RefCount & ~(0x7 << 28)) | ((state & 0x7) << 28); }

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (base)
            class MovieRoot : public ASMovieRootBase
            {
            };

            class VM
            {
            };

            // src: PDB 1.10.155 (member, GetMovieRoot, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                MovieImpl* GetMovieImpl() const { return GetMovieRoot()->GetMovieImpl(); }

                uint8_t unknown000[0x2d0];
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            template <class Pointee> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    class DisplayObject : public fl::Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator=, SetPtr, GetPtr, AddRef, Release)
            template <>
            class SPtr<Instances::fl_display::DisplayObject>
            {
            public:
                SPtr& operator=(Instances::fl_display::DisplayObject* object) { return SetPtr(object); }

                SPtr& SetPtr(Instances::fl_display::DisplayObject* object)
                {
                    if (object != pObject)
                    {
                        Release();
                        if (object)
                        {
                            object->AddRef();
                        }
                        pObject = object;
                    }
                    return *this;
                }

                Instances::fl_display::DisplayObject* GetPtr() const { return pObject; }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Instances::fl_display::DisplayObject*>(
                                reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                Instances::fl_display::DisplayObject* pObject;
            };

            // src: PDB 1.10.155 (base, members, slots, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                virtual void Bind(DisplayObject* object);
                virtual void OnRemoved(bool frameRemoved);
                virtual unsigned int CreateASInstance(bool runConstructor);

                // the collector may leave the low bit set: clear it
                Instances::fl_display::DisplayObject* GetAS3Obj() const
                {
                    Instances::fl_display::DisplayObject* object = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
                    unsigned __int64 bits = reinterpret_cast<unsigned __int64>(object);
                    if (bits & 1)
                    {
                        bits -= 1;
                    }
                    return reinterpret_cast<Instances::fl_display::DisplayObject*>(bits);
                }

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                DisplayObject* pDispObj;
                uint8_t unknown020[0x18];
            };

            // src: PDB 1.10.155 (bases)
            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            };

            // src: PDB 1.10.155 (ToAvmInteractiveObj); forced inline, as the library declares it
            __forceinline AvmInteractiveObj* ToAvmInteractiveObj(InteractiveObject* object)
            {
                if (!object)
                {
                    return 0;
                }
                return static_cast<AvmInteractiveObj*>(object->GetAvmObjImpl()->ToAvmInteractiveObjBase());
            }

            namespace Classes
            {
                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (base)
                    class Extensions : public Class
                    {
                    public:
                        void getTopMostEntity(SPtr<Instances::fl_display::DisplayObject>& result, double x, double y,
                                              bool testAll);
                    };

                    void Extensions::getTopMostEntity(SPtr<Instances::fl_display::DisplayObject>& result, double x,
                                                      double y, bool testAll)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        MovieImpl* movie = vm.GetMovieImpl();

                        // the stage point is given in pixels of the root; hit testing wants world twips
                        x = Render::PixelsToTwips(x);
                        y = Render::PixelsToTwips(y);
                        Render::Point<float> mousePos;

                        if (movie->GetMainContainer())
                        {
                            // root coordinates to world coordinates
                            Render::Matrix2x4<float> m;
                            movie->GetMainContainer()->GetWorldMatrix(&m);
                            Render::Point<float> rootPoint;
                            rootPoint.SetPoint(float(x), float(y));
                            m.Transform(&mousePos, rootPoint);
                        }
                        else
                        {
                            result = 0;
                            return;
                        }

                        InteractiveObject* top = movie->GetTopMostEntity(mousePos, 0, testAll, 0);
                        if (top)
                        {
                            AvmInteractiveObj* avm = ToAvmInteractiveObj(top);
                            avm->CreateASInstance(true);
                            result.SetPtr(avm->GetAS3Obj());
                        }
                        else
                        {
                            result = 0;
                        }
                    }
                }
            }
        }
    }
}
