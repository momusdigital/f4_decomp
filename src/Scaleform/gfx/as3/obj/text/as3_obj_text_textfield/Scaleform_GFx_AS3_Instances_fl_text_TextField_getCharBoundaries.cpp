#include "f4_common.h"

// src: PC_PDB_2019 0x1423b4520 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, enumerator and parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (function name): rounds to the nearest whole number, halves away from zero
    namespace Alg
    {
        template <class Number>
        inline int IRound(const Number value)
        {
            return (value > 0.0) ? (int)(value + 0.5) : (int)(value - 0.5);
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (function name and parameter): 20 twips make a pixel; the float form multiplies
        template <class Amount>
        Amount TwipsToPixels(Amount x)
        {
            return Amount(x / Amount(20.));
        }

        template <>
        inline float TwipsToPixels(float x)
        {
            return x * 0.05f;
        }

        // src: PDB 1.10.155 (members, constructor)
        template <class Element>
        class Point
        {
        public:
            Point(Element px, Element py) : x(px), y(py) {}

            Element x;
            Element y;
        };

        // src: PDB 1.10.155 (members, constructor)
        template <class Element>
        class Size
        {
        public:
            Size(Element width, Element height) : Width(width), Height(height) {}

            Element Width;
            Element Height;
        };

        template <class Element>
        class RectData;

        // src: PDB 1.10.155 (members). The float form starts on a 16-byte boundary, as the library declares it for its
        // SIMD builds.
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, constructor, SetRect, Clear, Width, Height)
        template <class Element>
        class Rect : public RectData<Element>
        {
        public:
            Rect() {}

            void SetRect(Element left, Element top, Element right, Element bottom)
            {
                this->x1 = left;
                this->y1 = top;
                this->x2 = right;
                this->y2 = bottom;
            }

            void SetRect(Element x, Element y, const Size<Element>& size) { SetRect(x, y, x + size.Width, y + size.Height); }
            void SetRect(const Point<Element>& corner, const Size<Element>& size) { SetRect(corner.x, corner.y, size); }

            // an empty rectangle at the origin
            void Clear() { SetRect(Point<Element>(0, 0), Size<Element>(0, 0)); }

            Element Width() const { return this->x2 - this->x1; }
            Element Height() const { return this->y2 - this->y1; }
        };

        namespace Text
        {
            // src: PDB 1.10.155 (GetCharBoundaries and its parameters)
            class DocView
            {
            public:
                bool GetCharBoundaries(Rect<float>* pCharRect, unsigned __int64 indexOfChar);
            };
        }
    }

    // src: PDB 1.10.155 (member, GetPtr, the member access)
    template <class Element>
    class Ptr
    {
    public:
        Element* GetPtr() const { return pObject; }
        Element* operator->() const { return pObject; }

    private:
        Element* pObject;
    };
    namespace GFx
    {
        // src: PDB 1.10.155 (class)
        class DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (base)
        class InteractiveObject : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (base, member, GetCharBoundaries and its parameters): only the document is used here
        class TextField : public InteractiveObject
        {
        public:
            bool GetCharBoundaries(Render::Rect<float>* pCharRect, unsigned __int64 indexOfChar)
            {
                return pDocument->GetCharBoundaries(pCharRect, indexOfChar);
            }

        private:
            uint8_t unknown000[0xe0];
            Ptr<Render::Text::DocView> pDocument;
        };
        namespace AS3
        {
            class WeakProxy;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= 0x8fbfffff;
                }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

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

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructor, destructor, operator=, Set, the conversion to a pointer,
            // AddRef, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* pointer = 0) : pObject(pointer) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& source) { return Set(source); }

                SPtr& Set(const SPtr& source)
                {
                    if (&source != this)
                    {
                        source.AddRef();
                        Release();
                        pObject = source.pObject;
                    }
                    return *this;
                }

                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = (reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                mutable T* pObject;
            };

            class Object;

            // src: PDB 1.10.155 (class, members, the kinds used here and the masks, constructors, destructor, SetNumber, SetKind,
            // Release and the helpers it calls): an ActionScript value; of its value union only the number is used here
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU() {}
                    VU(double number) : VNumber(number) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                void SetNumber(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            ReleaseInternal();
                        }
                    }
                }

            private:
                void SetKind(KindType kind) { Flags = (Flags & ~kindMask) | static_cast<unsigned long>(kind); }

                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            class Class;

            class VM
            {
            };

            // src: PDB 1.10.155 (base, members, ConstructInstance, _constructInstance and their parameters): only the
            // rectangle class is used here
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                uint8_t unknown000[0x398];
                SPtr<Class> RectangleClass;

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, member, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (base)
            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base; size)
                    class Object : public AS3::Object
                    {
                    private:
                        uint8_t unknown030[0x10];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base)
                    class Rectangle : public fl::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (base; size)
                    class EventDispatcher : public fl::Object
                    {
                    private:
                        uint8_t unknown040[0x18];
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, member): the loader information is not touched here
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    protected:
                        uint8_t unknown058[0x8];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };

                    // src: PDB 1.10.155 (base)
                    class InteractiveObject : public DisplayObject
                    {
                    };
                }

                namespace fl_text
                {
                    // src: PDB 1.10.155 (base, GetTextField, getCharBoundaries)
                    class TextField : public fl_display::InteractiveObject
                    {
                    public:
                        GFx::TextField* GetTextField() const { return static_cast<GFx::TextField*>(pDispObj.GetPtr()); }

                        void getCharBoundaries(SPtr<fl_geom::Rectangle>& result, long charIndex);
                    };

                    // ActionScript's TextField.getCharBoundaries(): the box of the character at charIndex, in whole
                    // pixels, as a new Rectangle; nothing when the text field has no such character.
                    void TextField::getCharBoundaries(SPtr<fl_geom::Rectangle>& result, long charIndex)
                    {
                        Render::Rect<float> charBounds;
                        charBounds.Clear();

                        if (GetTextField()->GetCharBoundaries(&charBounds, charIndex))
                        {
                            Value argv[4];
                            argv[0].SetNumber(Alg::IRound(Render::TwipsToPixels(charBounds.x1)));
                            argv[1].SetNumber(Alg::IRound(Render::TwipsToPixels(charBounds.y1)));
                            argv[2].SetNumber(Alg::IRound(Render::TwipsToPixels(charBounds.Width())));
                            argv[3].SetNumber(Alg::IRound(Render::TwipsToPixels(charBounds.Height())));

                            ASVM& machine = static_cast<ASVM&>(GetVM());
                            machine.ConstructInstance(result, machine.RectangleClass, 4, argv);
                        }
                    }
                }
            }
        }
    }
}