// Functions of Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142417230  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_extensions.cpp:217
// src: PC_PDB_2019 0x142417230 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x1, y1, x2, y2, X1, Y1, Width, Height)
        template <class T>
        struct Rect
        {
            T X1() const { return x1; }
            T Y1() const { return y1; }
            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }

            T x1;
            T y1;
            T x2;
            T y2;
        };

        typedef Rect<float> RectF;
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class, the virtual slot GetVisibleFrameRect; the slots before it are named by their offset)
        class MovieImpl
        {
        public:
            virtual void unknown000();
            virtual void unknown008();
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
            virtual Render::RectF GetVisibleFrameRect() const;
        };

        // src: PDB 1.10.155 (class, member pMovieImpl after the reference-counting head, GetMovieImpl)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

        private:
            unsigned char unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            class Object;
            class Class;
            class Traits;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class, base)
            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // SetState, AddRef); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                enum States
                {
                    State_InUse = 0
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

            private:
                void Increment() const { ++RefCount; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
            // the assignment from a pointer, GetPtr, AddRef, Release); a pointer with its low bit set holds no
            // reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* object);
                SPtr& operator=(T* object) { return SetPtr(object); }

                T* GetPtr() const { return pObject; }
                T* operator->() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = (reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, member pWeakProxy of the extra word)
            class WeakProxy;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing and from a
            // number, the destructor, the kind enumerators, GetKind, GetObjectA, the weak-reference and kind helpers,
            // AddRef, Release, ReleaseInternal, ReleaseWeakRef)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12
                };

                Value() : Flags(0), Bonus() {}
                Value(double v) : Flags(kNumber), Bonus(), value(v) {}
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
                Object* GetObjectA() const { return value.VS._1.VObj; }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
                union V1U
                {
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
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    VStruct VS;
                };

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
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

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before it are one gap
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

            // src: PDB 1.10.155 (class, base, member pTraits, the virtual slots up to Construct's neighbours (named by
            // their offset), GetVM)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknownVirtual030();
                virtual void unknown038();
                virtual void unknown040();
                virtual void unknown048();
                virtual void unknown050();
                virtual void unknown058();

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, base, members ParentClass and pPrototype, the virtual slot Construct)
            class Class : public Object
            {
            public:
                virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall);

            private:
                SPtr<Class> ParentClass;
                SPtr<Object> pPrototype;
            };

            namespace Instances
            {
                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base): the ActionScript Rectangle
                    class Rectangle : public Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members pMovieRoot and RectangleClass, the gaps between them, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieRoot* pMovieRoot;
                unsigned char unknown2d8[0xc0];
                SPtr<Class> RectangleClass;

                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }
            };

            namespace Classes
            {
                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (class, base, visibleRectGet)
                    class Extensions : public Class
                    {
                    public:
                        void visibleRectGet(SPtr<Instances::fl_geom::Rectangle>& result);

                    private:
                        unsigned char unknown050[0x10];
                    };

                    // written after the Scaleform GFx 4.3 source: the visible frame rectangle of the movie is read and
                    // handed to the ActionScript Rectangle class as four numbers (x, y, width, height); the made object
                    // is the result
                    void Extensions::visibleRectGet(SPtr<Instances::fl_geom::Rectangle>& result)
                    {
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        MovieImpl* proot = vm.GetMovieImpl();
                        Render::RectF visibleRect = proot->GetVisibleFrameRect();

                        Value params[] = { Value(visibleRect.X1()),
                                           Value(visibleRect.Y1()),
                                           Value(visibleRect.Width()),
                                           Value(visibleRect.Height()) };
                        Value r;
                        static_cast<ASVM&>(GetVM()).RectangleClass->Construct(r, 4, params, true);
                        result = static_cast<Instances::fl_geom::Rectangle*>(r.GetObjectA());
                    }
                }
            }
        }
    }
}
