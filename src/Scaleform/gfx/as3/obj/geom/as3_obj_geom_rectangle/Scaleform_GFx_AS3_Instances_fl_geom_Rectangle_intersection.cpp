#include "f4_common.h"

// src: PC_PDB_2019 0x1423d0200 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class Object;
            class Traits;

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

            // src: PDB 1.10.155 (class template, member pObject, GetPtr, the pointer access)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member pWeakProxy of the extra word)
            class WeakProxy;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors from nothing and from a
            // number, the destructor, the kind enumerators, GetKind, the weak-reference and kind helpers, Release,
            // ReleaseInternal, ReleaseWeakRef)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9
                };

                typedef double Number;

                Value() : Flags(0), Bonus() {}
                Value(Number v) : Flags(kNumber), Bonus(), value(v) {}
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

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

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                void DoNotCheck() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, ThrowUninitializedError, ConstructBuiltinObject, constructBuiltinObject); the members are gaps
            class VM
            {
            public:
                // src: PDB 1.10.155 (enumeration, the null-to-object conversion error)
                enum ErrorID
                {
                    eConvertNullToObjectError = 1009
                };

                // src: PDB 1.10.155 (class, members ID and Message, the constructor)
                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void ThrowUninitializedError(const Error& e);

                template <class ObjT>
                CheckResult ConstructBuiltinObject(SPtr<ObjT>& pobj, const char* gname, unsigned argc = 0, const Value* argv = 0)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned argc, const Value* argv);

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

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM); the dynamic attributes and the user data pointer are one gap
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;

            private:
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members height, width, x and y, GetX, GetY, GetWidth, GetHeight,
                    // intersects, intersection): the ActionScript Rectangle
                    class Rectangle : public Object
                    {
                    public:
                        double GetX() const { return x; }
                        double GetY() const { return y; }
                        double GetWidth() const { return width; }
                        double GetHeight() const { return height; }

                        bool isEmpty() const { return width <= 0 || height <= 0; }
                        void intersects(bool& result, Rectangle* toIntersect);
                        void intersection(SPtr<Rectangle>& result, Rectangle* toIntersect);

                        double height;
                        double width;
                        double x;
                        double y;
                    };

                    // written after the Scaleform GFx 4.3 source: a missing argument throws the conversion error; an empty
                    // rectangle (no width or no height, on either side) never meets another; otherwise the two meet
                    // unless one lies wholly beyond an edge of the other
                    // src: PC_PDB_2019 0x1423d0470 (function name, parameter names)
                    // @f4-second-body 0x1423d0470
                    void Rectangle::intersects(bool& result, Rectangle* toIntersect)
                    {
                        if (!toIntersect)
                        {
                            return GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
                        }
                        if (toIntersect->isEmpty() || isEmpty())
                        {
                            result = false;
                            return;
                        }
                        if (y + height >= toIntersect->y && toIntersect->y + toIntersect->height >= y &&
                            toIntersect->x + toIntersect->width >= x && x + width >= toIntersect->x)
                        {
                            result = true;
                        }
                        else
                        {
                            result = false;
                        }
                    }

                    // written after the Scaleform GFx 4.3 source: a missing argument throws the conversion error; two
                    // rectangles that do not intersect give an empty rectangle (four zeros), otherwise the new
                    // rectangle takes the larger left and top and the smaller right and bottom edges; either one is
                    // made by the builtin Rectangle class from four numbers
                    void Rectangle::intersection(SPtr<Rectangle>& result, Rectangle* toIntersect)
                    {
                        bool res1;
                        if (!toIntersect)
                        {
                            return GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
                        }
                        intersects(res1, toIntersect);
                        if (!res1)
                        {
                            const Value::Number zero = 0.0;
                            Value args[] = {Value(zero), Value(zero), Value(zero), Value(zero)};
                            return GetVM().ConstructBuiltinObject(result, "flash.geom.Rectangle", 4, args).DoNotCheck();
                        }

                        Value::Number x1 = toIntersect->GetX();
                        Value::Number y1 = toIntersect->GetY();
                        Value::Number right1 = x1 + toIntersect->GetWidth();
                        Value::Number bottom1 = y1 + toIntersect->GetHeight();

                        x1 = x > x1 ? x : x1;
                        right1 = x + width > right1 ? right1 : x + width;
                        y1 = y > y1 ? y : y1;
                        bottom1 = y + height > bottom1 ? bottom1 : y + height;

                        Value args[] = {Value(x1), Value(y1), Value(right1 - x1), Value(bottom1 - y1)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Rectangle", 4, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
