#include "f4_common.h"

namespace Scaleform {
namespace GFx {
namespace AS3 {

    // src: Scaleform SDK (class shape)
    class Value {
    public:
        enum KindType { kNumber = 4, kThunkClosure = 9 };
        enum { kKindMask = 0x1f, kWeakRefBit = 9 };
        typedef double Number;

        Value(Number v) : Flags(kNumber), Bonus(0) { value.VNumber = v; }
        ~Value() { Release(); }

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > kThunkClosure; }
        bool IsWeakRef() const { return ((Flags >> kWeakRefBit) & 1) != 0; }

        void Release()
        {
            if (IsRefCounted()) {
                if (IsWeakRef())
                    ReleaseWeakRef();
                else
                    ReleaseInternal();
            }
        }

    private:
        void ReleaseWeakRef();
        void ReleaseInternal();  // Value::ReleaseInternal

    public:
        union VU {
            Number VNumber;
            void* VPtr;
        };

        unsigned int Flags;  // 00
        void* Bonus;         // 08
        VU value;            // 10
        void* value2;        // 18
    };

    class Object;

    template <class T>
    class SPtr {
    public:
        T* pObject;
    };

    class CheckResult {
    public:
        bool Result;
    };

    class VM {
    public:
        template <class T>
        CheckResult constructBuiltinObject(SPtr<T>& obj, const char* name, unsigned argc, const Value* argv)
        {
            return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(obj), name, argc, argv);
        }

    private:
        CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* name, unsigned argc, const Value* argv);
    };

    class Traits {
    public:
        VM& GetVM() const { return *pVM; }

        char pad00[0x80];
        VM* pVM;  // 80
    };

    namespace Instances {
        namespace fl {
            // Reasoned layout: only the members this unit reads.
            class Object {
            public:
                VM& GetVM() const { return pTraits->GetVM(); }

                char pad00[0x28];
                Traits* pTraits;  // 28
                char pad30[0x40 - 0x30];
            };
        }

        namespace fl_geom {
            class Point;

            // src: PC_PDB_2019 (class and member names, layout)
            class Rectangle : public fl::Object {
            public:
                void bottomRightGet(SPtr<Point>& result);

                Value::Number height;  // 40
                Value::Number width;   // 48
                Value::Number x;       // 50
                Value::Number y;       // 58
            };
        }
    }

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1423cd3f0
void Instances::fl_geom::Rectangle::bottomRightGet(SPtr<Point>& result)
{
    Value args[] = {Value(x + width), Value(y + height)};
    GetVM().constructBuiltinObject(result, "flash.geom.Point", 2, args);
}
