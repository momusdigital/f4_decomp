// Functions of Scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <math.h>
#include <new>

// @f4 0x1423c8e20  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.cpp:564
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_AS3Constructor {
// src: PC_PDB_2019 0x1423c8e20 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, union, member, method, enumerator and parameter names, layouts, virtual slots, base
// classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member). The float form starts on a 16-byte boundary, as the library declares it for its
        // SIMD builds.
        template <class Element>
        class Matrix3x4Data
        {
        public:
            Element M[3][4];
        };

        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, the no-initialization constructor and its enumeration, the constructor from twelve
        // values, the copy constructor, assignment and Set overloads): a 3D transform, three rows
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Matrix3x4(NoInitType) {}

            Matrix3x4(Element m00, Element m01, Element m02, Element m03,
                      Element m10, Element m11, Element m12, Element m13,
                      Element m20, Element m21, Element m22, Element m23)
            {
                this->M[0][0] = m00;
                this->M[0][1] = m01;
                this->M[0][2] = m02;
                this->M[0][3] = m03;
                this->M[1][0] = m10;
                this->M[1][1] = m11;
                this->M[1][2] = m12;
                this->M[1][3] = m13;
                this->M[2][0] = m20;
                this->M[2][1] = m21;
                this->M[2][2] = m22;
                this->M[2][3] = m23;
            }

            Matrix3x4(const Matrix3x4& other) { *this = other; }

            const Matrix3x4& operator=(const Matrix3x4& other)
            {
                Set(other);
                return *this;
            }

            void Set(const Element* values, int count) { memcpy(this->M, values, count * sizeof(Element)); }
            void Set(const Matrix3x4& other) { Set(&other.M[0][0], 12); }
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, Data, Transpose, the conversion to a float Matrix3x4): a 3D transform, four rows
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Element* Data() { return &this->M[0][0]; }
            void Transpose();

            // the first three rows, each value narrowed to a float
            operator Matrix3x4<float>()
            {
                return Matrix3x4<float>(static_cast<float>(this->M[0][0]), static_cast<float>(this->M[0][1]),
                                        static_cast<float>(this->M[0][2]), static_cast<float>(this->M[0][3]),
                                        static_cast<float>(this->M[1][0]), static_cast<float>(this->M[1][1]),
                                        static_cast<float>(this->M[1][2]), static_cast<float>(this->M[1][3]),
                                        static_cast<float>(this->M[2][0]), static_cast<float>(this->M[2][1]),
                                        static_cast<float>(this->M[2][2]), static_cast<float>(this->M[2][3]));
            }
        };
    }

    class MemoryHeap;

    template <class Element, int Id> class AllocatorDH;
    template <class Element, class Store, class Policy> struct ArrayDataBase;
    template <class Element, class Store, class Policy> struct ArrayDataDH;
    template <class Contents> class ArrayBase;
    template <class Element, int Id, class Policy> class ArrayDH;

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (members)
    template <>
    struct ArrayDataBase<double, AllocatorDH<double, 2>, ArrayDefaultPolicy>
    {
        double* Data;
        unsigned __int64 Size;
        ArrayDefaultPolicy Policy;
    };

    // src: PDB 1.10.155 (base, member)
    template <>
    struct ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy>
        : public ArrayDataBase<double, AllocatorDH<double, 2>, ArrayDefaultPolicy>
    {
        const MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (member, GetSize, the element access)
    template <>
    class ArrayBase<ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        const double& operator[](unsigned __int64 index) const { return Data.Data[index]; }

    private:
        ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy> Data;
    };

    // src: PDB 1.10.155 (base)
    template <>
    class ArrayDH<double, 2, ArrayDefaultPolicy>
        : public ArrayBase<ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy> >
    {
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members, Release, ReleaseNode)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            ASStringManager* pManager;
            uint8_t unknown010[0x8];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        class ASStringNodeHolder
        {
        public:
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
        };

        // src: PDB 1.10.155 (base, destructor, the comparison with a C string)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }

            bool operator==(const char* text) const { return strcmp(ToCStr(), text) == 0; }
        };

        // src: PDB 1.10.155 (virtual slots 0 and 5 with their names); the slots this function does not call are named
        // by their vtable offsets
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void SetMatrix3D(const Render::Matrix3x4<float>& m);
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (class, members, the kinds used here and the masks, constructor, destructor, IsObject,
            // GetObject, Assign, SetKind, the conversions to a number, Release and the helpers it calls): an
            // ActionScript value; of its value union only the number and the object are used here
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kClassTraits = 9,
                    kNamespace = 11,
                    kThunkClosure = 0x10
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

                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VU() {}
                    VU(double number) : VNumber(number) {}

                    operator double&() { return VNumber; }
                    operator double() const { return VNumber; }

                    double VNumber;
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

                static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }
                Object* GetObject() const { return value.VS._1.VObj; }

                void Assign(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

                operator double&() { return value; }
                operator double() const { return value; }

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

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

            private:
                uint8_t unknown008[0x18];
                unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, the conversion to a pointer)
            template <class T>
            class SPtr
            {
            public:
                operator T*() const { return pObject; }

            private:
                T* pObject;
            };

            // src: PDB 1.10.155 (base, virtual slot 4 with its name); the other slots this function does not call are
            // named by their vtable offsets
            class Traits : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual ASString GetName() const = 0;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetName)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                ASString GetName() const { return GetTraits().GetName(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (slot 0, members)
            class ArrayBase
            {
            public:
                virtual ~ArrayBase();

            private:
                uint8_t unknown008[0x10];
            };

            template <class Element> class VectorBase;

            // src: PDB 1.10.155 (base, member, GetSize, Get)
            template <>
            class VectorBase<double> : public ArrayBase
            {
            public:
                unsigned int GetSize() const { return static_cast<unsigned int>(ValueA.GetSize()); }

                void Get(unsigned int ind, Value& v) const
                {
                    if (ind < GetSize())
                    {
                        v.Assign(ValueA[ind]);
                    }
                }

            private:
                ArrayDH<double, 2, ArrayDefaultPolicy> ValueA;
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

                namespace fl_vec
                {
                    // src: PDB 1.10.155 (base, member, Get)
                    class Vector_double : public fl::Object
                    {
                    public:
                        void Get(unsigned int ind, Value& v) const { V.Get(ind, v); }

                    private:
                        VectorBase<double> V;
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, AS3Constructor)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void AS3Constructor(unsigned int argc, const Value* argv);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D constructor: sixteen numbers are taken as they are; a single Vector of
                    // numbers is read element by element (an element past its end leaves its value as it was) and
                    // transposed, and the display object, if any, gets the result as its 3D matrix.
                    void Matrix3D::AS3Constructor(unsigned int argc, const Value* argv)
                    {
                        if (argc == 16)
                        {
                            for (int i = 0; i < 16; i++)
                            {
                                mat4.Data()[i] = argv[i];
                            }
                        }
                        else if (argc == 1)
                        {
                            if (!argv[0].IsObject() || !(argv[0].GetObject()->GetName() == "Vector$double"))
                            {
                                return;
                            }

                            fl_vec::Vector_double* vec = static_cast<fl_vec::Vector_double*>(argv[0].GetObject());
                            for (int i = 0; i < 16; i++)
                            {
                                Value v;
                                vec->Get(i, v);
                                mat4.Data()[i] = v;
                            }
                            mat4.Transpose();

                            if (pDispObj)
                            {
                                Render::Matrix3x4<float> m(mat4);
                                pDispObj->SetMatrix3D(m);
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_AS3Constructor

// @f4 0x1423cd540  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.cpp:281
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_clone {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

class Value {
    enum KindType {
        kUndefined = 0,
        kNumber = 4,
        kLastPrimitive = 9,
        KindMask = 0x1f,
        WeakRefShift = 9
    };
    union Payload {
        double Number;
        struct {
            void* First;
            void* Second;
        } Closure;
        Payload() {}
        explicit Payload(double number) : Number(number) {}
    };
    unsigned Flags;
    void* pWeakProxy;
    Payload Data;

    void ReleaseWeakRef();
    void ReleaseRef()
    {
        const unsigned flags = Flags;
        if (static_cast<KindType>(flags & KindMask) > kLastPrimitive) {
            const unsigned char refFlags = static_cast<unsigned char>(flags >> WeakRefShift);
            if (refFlags & 1)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

public:
    Value() : Flags(kUndefined), pWeakProxy(nullptr) {}
    ~Value() { ReleaseRef(); }
    void SetNumber(double number)
    {
        ReleaseRef();
        Flags &= ~KindMask;
        Flags |= kNumber;
        Data = Payload(number);
    }
};

class Object;
template <class T> class SPtr {
    T* pObject;
};
class CheckResult {
    bool Result;

public:
    ~CheckResult() {}
};
class VM {
    CheckResult constructBuiltinObject(SPtr<Object>& result, const char* name, unsigned argc, const Value* argv);

public:
    template <class T> CheckResult ConstructBuiltinObject(SPtr<T>& result, const char* name, unsigned argc, const Value* argv)
    {
        return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(result), name, argc, argv);
    }
};

namespace InstanceTraits {
class Traits {
    char unidentifiedTraits[0x80];
    VM* pVM;

public:
    VM& GetVM() const { return *pVM; }
};
}

namespace Instances {
namespace fl_geom {
class Matrix3D {
    char unidentifiedObjectPrefix[0x28];
    InstanceTraits::Traits* pTraits;
    char unidentifiedObjectSuffix[0x10];
    double Matrix[16];

public:
    void clone(SPtr<Matrix3D>& result);
};

// src: PC_PDB_2019 0x1423cd540
void Matrix3D::clone(SPtr<Matrix3D>& result)
{
    Value args[16];
    for (unsigned i = 0; i < 16; ++i)
        args[i].SetNumber(Matrix[i]);

    pTraits->GetVM().ConstructBuiltinObject(result, "flash.geom.Matrix3D", 16, args);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_clone

// @f4 0x1423cd690  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix.cpp:126
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_clone {
// src: PC_PDB_2019 0x1423cd690 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;
            class Object;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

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

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, destructor, operator*, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T& operator*() const { return *pObject; }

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

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructor from a number, destructor, kind helpers, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value(double v) : Flags(kNumber), value(v) {}
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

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
                            Scaleform_GFx_AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void Scaleform_GFx_AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, constructors, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                // release builds do not track whether the result was looked at
                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (ConstructBuiltinObject, constructBuiltinObject)
            class VM
            {
            public:
                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& obj, const char* className, unsigned int argc, const Value* argv)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(obj), className, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, clone)
                    class Matrix : public fl::Object
                    {
                    public:
                        void clone(SPtr<Matrix>& result);

                        uint8_t unknown030[0x10];
                        double a;
                        double b;
                        double c;
                        double d;
                        double tx;
                        double ty;
                    };

                    void Matrix::clone(SPtr<Matrix>& result)
                    {
                        // the VM builds a new matrix from this one's six entries
                        Value args[] = {Value(a), Value(b), Value(c), Value(d), Value(tx), Value(ty)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Matrix", 6, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_clone

// @f4 0x1423cd8a0  Scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle.cpp:221
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_clone {
// src: PC_PDB_2019 0x1423cd8a0 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;
            class Object;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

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

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, destructor, operator*, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T& operator*() const { return *pObject; }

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

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructor from a number, destructor, kind helpers, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value(double v) : Flags(kNumber), value(v) {}
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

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
                            Scaleform_GFx_AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void Scaleform_GFx_AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, constructors, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                // release builds do not track whether the result was looked at
                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (ConstructBuiltinObject, constructBuiltinObject)
            class VM
            {
            public:
                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& obj, const char* className, unsigned int argc, const Value* argv)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(obj), className, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, clone)
                    class Rectangle : public fl::Object
                    {
                    public:
                        void clone(SPtr<Rectangle>& result);

                        uint8_t unknown030[0x10];
                        double height;
                        double width;
                        double x;
                        double y;
                    };

                    void Rectangle::clone(SPtr<Rectangle>& result)
                    {
                        // a new rectangle built by the VM from this one's position and size
                        Value args[] = {Value(x), Value(y), Value(width), Value(height)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Rectangle", 4, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_clone

// @f4 0x1423cd9b0  Scaleform/gfx/as3/obj/geom/as3_obj_geom_vector3d.cpp:183
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_clone {
// src: PC_PDB_2019 0x1423cd9b0 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;
            class Object;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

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

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, destructor, operator*, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                T& operator*() const { return *pObject; }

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

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructor from a number, destructor, kind helpers, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union VU
                {
                    VU(double v) : VNumber(v) {}

                    double VNumber;
                    uint8_t unknown000[0x10];
                };

                Value(double v) : Flags(kNumber), value(v) {}
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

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
                            Scaleform_GFx_AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void Scaleform_GFx_AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, constructors, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                // release builds do not track whether the result was looked at
                void DoNotCheck() const {}

                bool Result;
            };

            // src: PDB 1.10.155 (ConstructBuiltinObject, constructBuiltinObject)
            class VM
            {
            public:
                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& obj, const char* className, unsigned int argc, const Value* argv)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(obj), className, argc, argv);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& obj, const char* className, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, clone)
                    class Vector3D : public fl::Object
                    {
                    public:
                        void clone(SPtr<Vector3D>& result);

                        uint8_t unknown030[0x10];
                        double x;
                        double y;
                        double z;
                        double w;
                    };

                    void Vector3D::clone(SPtr<Vector3D>& result)
                    {
                        // a new vector built by the VM from this one's four components
                        Value args[] = {Value(x), Value(y), Value(z), Value(w)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Vector3D", 4, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_clone

// @f4 0x1423cdb70  Scaleform/gfx/as3/obj/geom/as3_obj_geom_transform.cpp:76
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_colorTransformGet_SPtr {
// src: PC_PDB_2019 0x1423cdb70 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, enumerator and parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member): a colour transform, the multiplying row first, then the adding row. The rows
        // start on a 16-byte boundary, as the library declares them for its SIMD builds.
        class Cxform
        {
        public:
            __declspec(align(16)) float M[2][4];
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (GetCxform)
        class DisplayObjectBase
        {
        public:
            const Render::Cxform& GetCxform() const;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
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
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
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
            // colour transform class is used here
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                uint8_t unknown000[0x300];
                SPtr<Class> ColorTransformClass;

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
                    class ColorTransform : public fl::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, colorTransformGet)
                    class Transform : public fl::Object
                    {
                    public:
                        void colorTransformGet(SPtr<ColorTransform>& result);

                    private:
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Transform.colorTransform: the display object's own colour transform as a new
                    // ColorTransform. Its offsets are scaled from 0..1 to 0..255.
                    void Transform::colorTransformGet(SPtr<ColorTransform>& result)
                    {
                        ASVM& machine = static_cast<ASVM&>(GetVM());
                        SPtr<ColorTransform> pcolorTransform;
                        Value argv[8];
                        const Render::Cxform& objectCxform = pDispObj->GetCxform();

                        argv[0].SetNumber(objectCxform.M[0][0]);
                        argv[1].SetNumber(objectCxform.M[0][1]);
                        argv[2].SetNumber(objectCxform.M[0][2]);
                        argv[3].SetNumber(objectCxform.M[0][3]);
                        argv[4].SetNumber(objectCxform.M[1][0] * 255);
                        argv[5].SetNumber(objectCxform.M[1][1] * 255);
                        argv[6].SetNumber(objectCxform.M[1][2] * 255);
                        argv[7].SetNumber(objectCxform.M[1][3] * 255);

                        machine.ConstructInstance(pcolorTransform, machine.ColorTransformClass, 8, argv);

                        result = pcolorTransform;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_colorTransformGet_SPtr

// @f4 0x1423ce2b0  Scaleform/gfx/as3/obj/geom/as3_obj_geom_transform.cpp:110
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_concatenatedColorTransformGet_SPtr {
// src: PC_PDB_2019 0x1423ce2b0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, enumerator and parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member, constructor, Append): a colour transform, the multiplying row first, then the
        // adding row. The rows start on a 16-byte boundary, as the library declares them for its SIMD builds.
        class Cxform
        {
        public:
            Cxform();

            void Append(const Cxform& c);

            __declspec(align(16)) float M[2][4];
        };
    }

    namespace GFx
    {
        class InteractiveObject;

        // src: PDB 1.10.155 (member, GetCxform, GetParent): only the parent link is used here
        class DisplayObjectBase
        {
        public:
            const Render::Cxform& GetCxform() const;
            InteractiveObject* GetParent() const { return pParent; }

        private:
            uint8_t unknown000[0x38];
            InteractiveObject* pParent;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (base)
        class InteractiveObject : public DisplayObject
        {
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
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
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
            // colour transform class is used here
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                uint8_t unknown000[0x300];
                SPtr<Class> ColorTransformClass;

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
                    class ColorTransform : public fl::Object
                    {
                    };

                    // src: PDB 1.10.155 (base, member, concatenatedColorTransformGet)
                    class Transform : public fl::Object
                    {
                    public:
                        void concatenatedColorTransformGet(SPtr<ColorTransform>& result);

                    private:
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Transform.concatenatedColorTransform: the colour transforms of the display object
                    // and of every parent above it, combined, as a new ColorTransform. Its offsets are scaled from
                    // 0..1 to 0..255.
                    void Transform::concatenatedColorTransformGet(SPtr<ColorTransform>& result)
                    {
                        SPtr<ColorTransform> pcolorTransform;
                        Render::Cxform cform;
                        Value argv[8];

                        ASVM& machine = static_cast<ASVM&>(GetVM());
                        DisplayObject* object = pDispObj;

                        while (object)
                        {
                            cform.Append(object->GetCxform());
                            object = object->GetParent();
                        }

                        argv[0].SetNumber(cform.M[0][0]);
                        argv[1].SetNumber(cform.M[0][1]);
                        argv[2].SetNumber(cform.M[0][2]);
                        argv[3].SetNumber(cform.M[0][3]);
                        argv[4].SetNumber(cform.M[1][0] * 255);
                        argv[5].SetNumber(cform.M[1][1] * 255);
                        argv[6].SetNumber(cform.M[1][2] * 255);
                        argv[7].SetNumber(cform.M[1][3] * 255);

                        machine.ConstructInstance(pcolorTransform, machine.ColorTransformClass, 8, argv);

                        result = pcolorTransform;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_concatenatedColorTransformGet_SPtr

// @f4 0x1423ce6f0  Scaleform/gfx/as3/obj/geom/as3_obj_geom_transform.cpp:143
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_concatenatedMatrixGet_SPtr {
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
    unsigned Flags;
    void *Bonus;
    union NumberData { double number; void* objectAndClosure[2]; } data;
    void release() {
        if (static_cast<int>(Flags & 31) > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
public:
    Value() : Flags(0), Bonus(0) {}
    ~Value() { release(); }
    void setNumber(const double& n) {
        release();
        NumberData value;
        value.number = n;
        Flags = (Flags & ~31u) | 4;
        data = value;
    }
};
class Object {
public:
    char gcState[32];
    unsigned RefCount;
    void addRef() { ++RefCount; RefCount &= 0x8fbfffff; }
    void release() {
        if (RefCount & 0x3fffff) {
            --RefCount;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
        }
    }
};
template<class T> class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
    void release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject)-1);
            else
                pObject->release();
        }
    }
    ~SPtr() { release(); }
    void assign(const SPtr& rhs) {
        if (&rhs != this) {
            if (rhs.pObject) rhs.pObject->addRef();
            release();
            pObject = rhs.pObject;
        }
    }
};
extern bool Scaleform_GFx_AS3_ASVM_constructInstance(void*, void*, void*,unsigned,const void*);
class ASVM {
public:
    char vmState[744];
    Object *matrixClass;
};
struct Traits { char state[128]; ASVM* pVM; };
struct __declspec(align(16)) Matrix2F {
    float M[2][4];
    Matrix2F() {
        extern const __m128 xmm_0000000000000000000000003f800000, xmm_00000000000000003f80000000000000;
        _mm_store_ps(M[0], xmm_0000000000000000000000003f800000);
        _mm_store_ps(M[1], xmm_00000000000000003f80000000000000);
    }
};
extern void *Scaleform_Render_Matrix2x4_float_Append(Matrix2F *, const Matrix2F &);
class DisplayObject {
public:
    virtual ~DisplayObject();
    virtual void reserved();
    virtual const Matrix2F& getMatrix() const;
    char displayState[0x30];
    DisplayObject *pParent;
};
namespace Instances { namespace fl_geom {
class Matrix : public Object {};
class Transform {
    char objectState[40];
    Traits* pTraits;
    char transformState[16];
    DisplayObject* pDispObj;
public:
    void concatenatedMatrixGet(SPtr<Matrix>& result);
};
// src: PC_PDB_2019 0x1423ce6f0
void Transform::concatenatedMatrixGet(SPtr<Matrix>& result) {
    SPtr<Matrix> pmatrix;
    Matrix2F gmatrix;
    Value argv[6];
    ASVM *vm = pTraits->pVM;
    for (DisplayObject *object = pDispObj; object; object = object->pParent)
        Scaleform_Render_Matrix2x4_float_Append(&gmatrix, object->getMatrix());
    argv[0].setNumber(gmatrix.M[0][0]);
    argv[1].setNumber(gmatrix.M[1][0]);
    argv[2].setNumber(gmatrix.M[0][1]);
    argv[3].setNumber(gmatrix.M[1][1]);
    argv[4].setNumber(gmatrix.M[0][3] * 0.05f);
    argv[5].setNumber(gmatrix.M[1][3] * 0.05f);
    Scaleform_GFx_AS3_ASVM_constructInstance(vm,&pmatrix,vm->matrixClass,6,argv);
    result.assign(pmatrix);
}
} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_concatenatedMatrixGet_SPtr

// @f4 0x1423d1770  Scaleform/gfx/as3/obj/geom/as3_obj_geom_transform.cpp:290
#pragma push_macro("SF_DEGTORAD")
#pragma push_macro("SF_MATH_PI")
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_perspectiveProjectionGet_SPtr {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Geom/AS3_Obj_Geom_Transform.cpp:289, Transform::perspectiveProjectionGet

namespace Scaleform {

typedef unsigned int        UInt32;
typedef unsigned __int64    UInt64;
typedef unsigned __int64    UPInt;

} // namespace Scaleform

namespace Scaleform { namespace Render {

// src: Render/Render_Types2D.h:429 (Center), :440 (Width)
template <typename T>
class Point
{
public:
    T x;
    T y;
    Point() { }
    Point(T x2, T y2) { SetPoint(x2, y2); }
    Point(const Point<T>& pt) { SetPoint(pt); }
    void SetPoint(T x2, T y2) { x = x2; y = y2; }
    void SetPoint(const Point<T>& pt) { SetPoint(pt.x, pt.y); }
    const Point<T>& operator = (const Point<T>& pt) { SetPoint(pt); return *this; }
};

template <typename T>
class Rect
{
public:
    __declspec(align(16)) T x1; // src: Render/Render_Types2D.h:833 (RectData<float> specialization, SF_SIMD_ALIGN), Kernel/SF_SIMD_SSE.h:27
    T y1;
    T x2;
    T y2;
    T Width() const { return x2 - x1; }
    T Height() const { return y2 - y1; }
    T HCenter() const { return (x2 + x1) / 2; }
    T VCenter() const { return (y2 + y1) / 2; }
    Point<T> Center() const { return Point<T>(HCenter(), VCenter()); }
};

typedef Point<float> PointF;
typedef Rect<float>  RectF;

// src: Render/Render_Twips.h:28
template <typename T> T TwipsToPixels(T x) { return T((x) / T(20.)); }
template <> inline float TwipsToPixels(float x) { return x * 0.05f; }
template <> inline double TwipsToPixels(double x) { return x * 0.05; }

}} // namespace Scaleform::Render

namespace Scaleform { namespace GFx {

class MovieImpl;
class DisplayObject;
class DisplayObjContainer;
class InteractiveObject;

// src: GFx/GFx_ASUtils.h:78 (NumberUtil helpers are inline bit tests there)
namespace NumberUtil {

inline bool IsNaN(double v)
{
    union
    {
        UInt64 I;
        double D;
    } u;
    u.D = v;
    return ((u.I & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL && (u.I & 0xFFFFFFFFFFFFFULL));
}

} // namespace NumberUtil

// src: GFx/GFx_DisplayObject.h:145 (DisplayObjectBase; virtual order and fields as in the header)
class DisplayObjectBase
{
public:
    struct PerspectiveDataType
    {
        double FieldOfView;
        double FocalLength;
        Render::PointF ProjectionCenter;
    };
    virtual ~DisplayObjectBase();
protected:
    virtual void* CreateRenderNode() const;
public:
    virtual void* GetMatrix() const;
    virtual void* SetMatrix(const void* m);
    virtual void* GetMatrix3D() const;
    virtual void* SetMatrix3D(const void* m);
    virtual void* GetProjectionMatrix3D() const;
    virtual void* SetProjectionMatrix3D(const void* m);
    virtual void* ClearProjectionMatrix3D();
    virtual void* GetViewMatrix3D() const;
    virtual void* SetViewMatrix3D(const void* m);
    virtual void* ClearViewMatrix3D();
    virtual void* UpdateViewAndPerspective();
    virtual void* UpdateTransform3D();
    virtual bool  Has3D();
    virtual void* GetBlendMode() const;
    virtual void* SetBlendMode(int blend);
    virtual float GetRatio() const;
    virtual void* SetRatio(float ratio);
    virtual void* SetScale9Grid(const Render::RectF& rect);
    virtual void* PropagateScale9GridExists();
    virtual void* SetX(double x);
    virtual double GetX() const;
    virtual void* SetY(double y);
    virtual double GetY() const;
    virtual void* SetZ(double z);
    virtual double GetZ() const;
    virtual void* SetXScale(double xscale);
    virtual double GetXScale() const;
    virtual void* SetYScale(double yscale);
    virtual double GetYScale() const;
    virtual void* SetZScale(double zscale);
    virtual double GetZScale() const;
    virtual void* SetRotation(double rotation);
    virtual double GetRotation() const;
    virtual void* SetXRotation(double xrotation);
    virtual double GetXRotation() const;
    virtual void* SetYRotation(double yrotation);
    virtual double GetYRotation() const;
    virtual void  SetFOV(double fovdeg);
    virtual double GetFOV() const;
    virtual void  SetFocalLength(double focalLength);
    virtual double GetFocalLength() const;
    virtual void  SetProjectionCenter(Render::PointF projCenter);
    virtual Render::PointF GetProjectionCenter() const;
    Render::PointF GlobalToLocal(const Render::PointF& ptIn) const; // src: GFx/GFx_DisplayObject.h:426
    InteractiveObject* GetParent() const { return pParent; } // src: GFx/GFx_DisplayObject.h:243
    const PerspectiveDataType* GetPerspectiveDataPtr() const { return pPerspectiveData; } // src: GFx/GFx_DisplayObject.h:654
protected:
    char pad[0x38 - 8];
    InteractiveObject* pParent;
    char pad2[0x58 - 0x40];
    const PerspectiveDataType* pPerspectiveData;
};

class InteractiveObject : public DisplayObjectBase
{
};

class DisplayObject : public DisplayObjectBase
{
};

class DisplayObjContainer : public DisplayObject
{
};

// src: GFx/GFx_ASMovieRootBase.h:41
class ASMovieRootBase
{
    char pad[0x10 - 8];
protected:
    MovieImpl* pMovieImpl;
public:
    virtual ~ASMovieRootBase();
    virtual void* SetMovie();
    virtual void* AdvanceFrame();
    virtual void* ChangeMouseCursorType();
    virtual void* CheckAvm();
    virtual void* ClearDisplayList();
    virtual void* CreateMovieDefRootNode();
    virtual void* DoActions();
    virtual void* FindTarget();
    virtual void* ForceCollect();
    virtual void* ForceEmergencyCollect();
    virtual void* SuspendGC();
    virtual void* ScheduleGC();
    virtual void* GenerateMouseEvents();
    virtual void* GenerateTouchEvents();
    virtual void* GenerateGestureEvents();
    virtual DisplayObjContainer* GetRootMovie(DisplayObject* dobj = 0) const; // src: GFx/GFx_ASMovieRootBase.h:107
    MovieImpl* GetMovieImpl() const { return pMovieImpl; } // src: GFx/GFx_ASMovieRootBase.h:57
};

// src: GFx/GFx_PlayerImpl.h:294 (MovieImpl; GetVisibleFrameRect and VisibleFrameRect as in the header)
class MovieImpl
{
    char pad[0xf0 - 8];
public:
    Render::RectF VisibleFrameRect;
    virtual ~MovieImpl();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* v10();
    virtual void* v11();
    virtual void* v12();
    virtual void* v13();
    virtual void* v14();
    virtual void* v15();
    virtual void* v16();
    virtual void* v17();
    virtual Render::RectF GetVisibleFrameRect() const; // src: GFx/GFx_PlayerImpl.h:710
    const Render::RectF& GetVisibleFrameRectInTwips() const { return VisibleFrameRect; } // src: GFx/GFx_PlayerImpl.h:711
};

}} // namespace Scaleform::GFx

namespace Scaleform { namespace GFx { namespace AS3 {

class Object;
class Traits;
class VM;
class Class;
class MovieRoot;

template <typename T> class SPtr;
template <int Stat> class RefCountCollector;

// src: GFx/AS3/AS3_GC.h:65
template <int Stat = 1>
class RefCountBaseGC
{
    friend class RefCountCollector<Stat>;
    template <typename T> friend class SPtr;
public:
    typedef RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild);
    enum
    {
        Mask_State            = 0x7,
        Shift_State           = 28,
        Flag_DelayedRelease   = 0x0800000,
        Flag_ToBeFinalized    = 0x0400000,
        Mask_RefCount         = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
private:
    union
    {
        Collector* _pRCC;
        UPInt      pRCCRaw;
    };
    union
    {
        const RefCountBaseGC* pNext;
        const RefCountBaseGC* pNextRoot;
    };
    union
    {
        const RefCountBaseGC* pPrev;
        const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32 RefCount;
    unsigned Decrement() const { return ((--RefCount) & Mask_RefCount); } // src: GFx/AS3/AS3_GC.h:174
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; } // src: GFx/AS3/AS3_GC.h:270
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    } // src: GFx/AS3/AS3_GC.h:308
    void Increment() const { ++RefCount; } // src: GFx/AS3/AS3_GC.h:168
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    } // src: GFx/AS3/AS3_GC.h:387
    void Release() const
    {
        if (IsRefCntZero())
            return;
        Decrement();
        ReleaseInternal();
    } // src: GFx/AS3/AS3_GC.h:578
    void ReleaseInternal() const; // src: GFx/AS3/AS3_GC.h:625
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
protected:
    virtual ~RefCountBaseGC() { }
};

typedef RefCountBaseGC<328> GASRefCountBaseType; // src: GFx/AS3/AS3_GC.h:1373, GFx/AS3/Abc/AS3_Abc_Type.h:78 (Mem_Stat = StatMV_VM = 320 + 8)

typedef GASRefCountBaseType GASRefCountBase;

// src: GFx/AS3/Abc/AS3_Abc_Type.h:133
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
    SPtr(ObjType* v = NULL) : pObject(v) { AddRef(); }
    SPtr(const SPtr<ObjType>& other) : pObject(other.pObject) { AddRef(); }
    ~SPtr() { Release(); }
    SelfType& operator = (const SelfType& other) { return Set(other); }
    SelfType& Set(const SelfType& other)
    {
        if (&other != this)
        {
            other.AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }
    ObjType* operator->() const { return pObject; }
    ObjType& operator*() const { return *pObject; }
    ObjType* GetPtr() const { return pObject; }
    operator ObjType*() const { return pObject; }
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
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }
    mutable ObjType* pObject;
};

// src: GFx/AS3/AS3_Value.h:250
class Value
{
public:
    typedef double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure
    };
    Value() : Flags(kUndefined) { } // src: GFx/AS3/AS3_Value.h:322
    ~Value() { Release(); } // src: GFx/AS3/AS3_Value.h:426
    void SetNumber(Number v) // src: GFx/AS3/AS3_Value.h:797
    {
        Release();
        SetKind(kNumber);
        value = v;
    }
private:
    enum { kindMask = 0x1F, weakRefMask = 0x200 }; // src: GFx/AS3/AS3_Value.h:1155
    static bool IsRefCounted(KindType k) { return k > kClassTraits; } // src: GFx/AS3/AS3_Value.h:1419
    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); } // src: GFx/AS3/AS3_Value.h:1158
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; } // src: GFx/AS3/AS3_Value.h:1144
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    } // src: GFx/AS3/AS3_Value.h:1549
    void ReleaseInternal(); // src: GFx/AS3/AS3_Value.h:1533
    void ReleaseWeakRef(); // src: GFx/AS3/AS3_Value.h:1536
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    } // src: GFx/AS3/AS3_Value.h:1576
    union Extra
    {
        Extra() : pWeakProxy(NULL) { } // src: GFx/AS3/AS3_Value.h:1589
        void* pWeakProxy;
    };
    union VU
    {
        VU() { } // src: GFx/AS3/AS3_Value.h:1640
        VU(Number v) { VNumber = v; } // src: GFx/AS3/AS3_Value.h:1652
        struct VStruct
        {
            void* _1;
            void* _2;
        };
        double  VNumber;
        VStruct VS;
    };
    UInt32 Flags;
    Extra  Bonus;
    VU     value;
};

class VM
{
    char pad[0x2d0];
};

// src: GFx/AS3/AS3_Traits.h:440 (Traits::GetVM returns *pVM; pVM sits at 0x80 in the game build)
class Traits : public GASRefCountBase
{
    char pad[0x80 - 0x28];
    VM* pVM;
public:
    VM& GetVM() const { return *pVM; }
};

// src: GFx/AS3/AS3_Object.h:535 (Object; pTraits and the dynamic-attributes storage end at 0x40)
class Object : public GASRefCountBase
{
    SPtr<Traits> pTraits;
    char DynAttrs[0x40 - 0x30];
public:
    const Traits& GetTraits() const { return *pTraits; } // src: GFx/AS3/AS3_Object.h:827
    VM& GetVM() const { return GetTraits().GetVM(); } // src: GFx/AS3/AS3_Object.h:848
};

class Class : public Object
{
};

class MovieRoot : public GFx::ASMovieRootBase
{
};

// src: GFx/AS3/AS3_MovieRoot.h:270
class ASVM : public VM
{
protected:
    MovieRoot* pMovieRoot;
public:
    SPtr<Class> GraphicsClass;
    SPtr<Class> TransformClass;
    SPtr<Class> MatrixClass;
    SPtr<Class> Matrix3DClass;
    SPtr<Class> PerspectiveProjectionClass;
    MovieRoot* GetMovieRoot() const { return pMovieRoot; } // src: GFx/AS3/AS3_MovieRoot.h:339
    GFx::MovieImpl* GetMovieImpl() const; // src: GFx/AS3/AS3_MovieRoot.h:1115
    template <class T>
    bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned argc = 0, const Value* argv = 0)
    {
        return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
    } // src: GFx/AS3/AS3_MovieRoot.h:351
private:
    bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned argc, const Value* argv); // src: GFx/AS3/AS3_MovieRoot.h:334
};

inline GFx::MovieImpl* ASVM::GetMovieImpl() const
{
    return GetMovieRoot()->GetMovieImpl();
} // src: GFx/AS3/AS3_MovieRoot.h:1115

namespace Instances { namespace fl_geom {

// src: Kernel/SF_Math.h:43, :57
#define SF_MATH_PI (double(3.14159265358979323846))
#define SF_DEGTORAD(d) (double(d) * (SF_MATH_PI) / (double(180.0)))

// src: GFx/AS3/Obj/Geom/AS3_Obj_Geom_PerspectiveProjection.h:75
class PerspectiveProjection : public Object
{
public:
    double CalculateFocalLength(float stageWidth)
    {
        return (stageWidth / 2.f) / tan(SF_DEGTORAD(fieldOfView / 2.f));
    } // src: GFx/AS3/Obj/Geom/AS3_Obj_Geom_PerspectiveProjection.cpp:187
    void SetFocalLength(double f) { focalLength = f; } // src: GFx/AS3/Obj/Geom/AS3_Obj_Geom_PerspectiveProjection.h:165
    Render::PointF projectionCenter;
    double focalLength;
    double fieldOfView;
    GFx::DisplayObject* pDispObj;
};

// src: GFx/AS3/Obj/Geom/AS3_Obj_Geom_Transform.h:85
class Transform : public Object
{
public:
    void perspectiveProjectionGet(SPtr<PerspectiveProjection>& result);
    GFx::DisplayObject* pDispObj; // src: GFx/AS3/Obj/Geom/AS3_Obj_Geom_Transform.h:170
};

// src: GFx/AS3/Obj/Geom/AS3_Obj_Geom_Transform.cpp:289
void Transform::perspectiveProjectionGet(SPtr<PerspectiveProjection>& result)
{
    if (pDispObj && pDispObj->GetPerspectiveDataPtr())
    {
        ASVM& asvm = static_cast<ASVM&>(GetVM());
        SPtr<PerspectiveProjection> pPerspectiveProjection;
        Value argv[4];

        bool bIsRoot = (asvm.GetMovieRoot()->GetRootMovie() == pDispObj);

        argv[0].SetNumber(pDispObj->GetFOV());
        argv[1].SetNumber(Render::TwipsToPixels(pDispObj->GetFocalLength()));

        Render::PointF ctr = (pDispObj->GetParent()) ? pDispObj->GetParent()->GlobalToLocal(pDispObj->GetProjectionCenter()) :
            pDispObj->GetProjectionCenter();
        if (bIsRoot || NumberUtil::IsNaN(ctr.x) || NumberUtil::IsNaN(ctr.y))
            ctr = asvm.GetMovieImpl()->GetVisibleFrameRectInTwips().Center();
        argv[2].SetNumber(Render::TwipsToPixels(ctr.x));
        argv[3].SetNumber(Render::TwipsToPixels(ctr.y));

        if (asvm.ConstructInstance(pPerspectiveProjection, asvm.PerspectiveProjectionClass, 4, argv))
        {
            pPerspectiveProjection->pDispObj = pDispObj;
            if (bIsRoot)
                pPerspectiveProjection->SetFocalLength(pPerspectiveProjection->CalculateFocalLength(asvm.GetMovieImpl()->GetVisibleFrameRect().Width()));
        }
        result = pPerspectiveProjection;
    }
}

}} // namespace Instances::fl_geom

}}} // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_perspectiveProjectionGet_SPtr
#pragma pop_macro("SF_DEGTORAD")
#pragma pop_macro("SF_MATH_PI")

// @f4 0x1423d1d70  Scaleform/gfx/as3/obj/geom/as3_obj_geom_transform.cpp:354
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_pixelBoundsGet_SPtr {
// src: PC_PDB_2019 0x1423d1d70 (function name, parameter and local names)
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

        // src: PDB 1.10.155 (members)
        template <class Element>
        class Point
        {
        public:
            Point(Element px, Element py) : x(px), y(py) {}

            Element x;
            Element y;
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

        // src: PDB 1.10.155 (base, TopLeft, Width, Height)
        template <class Element>
        class Rect : public RectData<Element>
        {
        public:
            Point<Element> TopLeft() const { return Point<Element>(this->x1, this->y1); }
            Element Width() const { return this->x2 - this->x1; }
            Element Height() const { return this->y2 - this->y1; }
        };

        template <class Element>
        class Matrix2x4;
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0, 2 and 61 with their names); the slots this function does not call are named
        // by their vtable offsets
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
        };


        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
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
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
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

                    // src: PDB 1.10.155 (base, member, pixelBoundsGet)
                    class Transform : public fl::Object
                    {
                    public:
                        void pixelBoundsGet(SPtr<Rectangle>& result);

                    private:
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Transform.pixelBounds: the display object's bounds under its own matrix, as a
                    // new Rectangle in whole pixels (the corner, the width and the height, each rounded). Nothing
                    // without a display object.
                    void Transform::pixelBoundsGet(SPtr<Rectangle>& result)
                    {
                        if (pDispObj)
                        {
                            ASVM& machine = static_cast<ASVM&>(GetVM());
                            SPtr<Rectangle> prectangle;
                            Value argv[4];

                            Render::Rect<float> bounds = pDispObj->GetBounds(pDispObj->GetMatrix());

                            argv[0].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.TopLeft().x)));
                            argv[1].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.TopLeft().y)));
                            argv[2].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.Width())));
                            argv[3].SetNumber(Alg::IRound(Render::TwipsToPixels(bounds.Height())));

                            machine.ConstructInstance(prectangle, machine.RectangleClass, 4, argv);

                            result = prectangle;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_pixelBoundsGet_SPtr

// @f4 0x1423d20f0  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.cpp:362
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_pointAt {
// src: PC_PDB_2019 0x1423d20f0 (function name, parameter names, locals posd, upd and m)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
template <class T>
class Ptr;

// src: PDB 1.10.155 (twips and pixels, the double form)
namespace Render
{
inline double PixelsToTwips(double x) { return x * 20.0; }

template <class T>
class Matrix4x4;
template <class T>
class Matrix2x4;
class TreeNode;

namespace ContextImpl
{
class Context;
}

// src: PDB 1.10.155 (class template Point3, members x, y and z, the constructors, SetPoint, Magnitude, Normalize, the
// difference of two points)
template <class T>
class Point3
{
public:
    Point3() {}
    Point3(T x2, T y2, T z2) { SetPoint(x2, y2, z2); }
    Point3(const Point3& pt) { SetPoint(pt); }

    void SetPoint(T x2, T y2, T z2)
    {
        x = x2;
        y = y2;
        z = z2;
    }
    void SetPoint(const Point3& pt) { SetPoint(pt.x, pt.y, pt.z); }

    T Magnitude() const { return sqrt(x * x + y * y + z * z); }

    void Normalize()
    {
        T length = Magnitude();
        x = x / length;
        y = y / length;
        z = z / length;
    }

    T Dot(const Point3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    void Cross(const Point3& a, const Point3& b)
    {
        x = a.y * b.z - a.z * b.y;
        y = a.z * b.x - a.x * b.z;
        z = a.x * b.y - a.y * b.x;
    }

    const Point3 operator-(const Point3& pt) const { return Point3(x - pt.x, y - pt.y, z - pt.z); }

    T x;
    T y;
    T z;
};

// src: PDB 1.10.155 (class template Matrix3x4, its data base, the constructors without initialisation and from another matrix, the assignment, Set, the elements)
template <class T>
class Matrix3x4Data
{
public:
    T M[3][4];
};

template <>
class Matrix3x4Data<float>
{
public:
    __declspec(align(16)) float M[3][4];
};

template <class T>
class Matrix3x4 : public Matrix3x4Data<T>
{
public:
    using Matrix3x4Data<T>::M;

    enum NoInitType
    {
        NoInit
    };

    Matrix3x4(NoInitType) {}
    Matrix3x4(const Matrix4x4<T>& m);
    Matrix3x4(const Matrix3x4& mat) { *this = mat; }

    const Matrix3x4& operator=(const Matrix3x4& m)
    {
        Set(m);
        return *this;
    }

    void View(const Point3<T>& eyePt, const Point3<T>& zAxis, const Point3<T>& upVec)
    {
        Point3<T> xAxis;
        xAxis.Cross(upVec, zAxis);
        xAxis.Normalize();
        Point3<T> yAxis;
        yAxis.Cross(zAxis, xAxis);

        M[0][0] = xAxis.x;
        M[0][1] = xAxis.y;
        M[0][2] = xAxis.z;
        M[0][3] = -xAxis.Dot(eyePt);

        M[1][0] = yAxis.x;
        M[1][1] = yAxis.y;
        M[1][2] = yAxis.z;
        M[1][3] = -yAxis.Dot(eyePt);

        M[2][0] = zAxis.x;
        M[2][1] = zAxis.y;
        M[2][2] = zAxis.z;
        M[2][3] = -zAxis.Dot(eyePt);
    }

    void Set(const T* pVals, int count) { memcpy(M, pVals, count * sizeof(T)); }
    void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
};

typedef Matrix3x4<float> Matrix3F;

// src: PDB 1.10.155 (class template Matrix4x4, its data base, Data, Transpose, Tx, Ty, Tz, the conversion to a 3x4 float matrix)
template <class T>
class Matrix4x4Data
{
public:
    T M[4][4];
};

template <class T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    using Matrix4x4Data<T>::M;

    enum NoInitType
    {
        NoInit
    };

    Matrix4x4(NoInitType) {}

    operator Matrix3F()
    {
        Matrix3F m(Matrix3F::NoInit);
        m.M[0][0] = static_cast<float>(M[0][0]);
        m.M[0][1] = static_cast<float>(M[0][1]);
        m.M[0][2] = static_cast<float>(M[0][2]);
        m.M[0][3] = static_cast<float>(M[0][3]);

        m.M[1][0] = static_cast<float>(M[1][0]);
        m.M[1][1] = static_cast<float>(M[1][1]);
        m.M[1][2] = static_cast<float>(M[1][2]);
        m.M[1][3] = static_cast<float>(M[1][3]);

        m.M[2][0] = static_cast<float>(M[2][0]);
        m.M[2][1] = static_cast<float>(M[2][1]);
        m.M[2][2] = static_cast<float>(M[2][2]);
        m.M[2][3] = static_cast<float>(M[2][3]);
        return m;
    }

    T* Data() { return M; }
    void Transpose();

    void View(const Point3<T>& eyePt, const Point3<T>& zAxis, const Point3<T>& upVec)
    {
        Matrix3x4<T>* view = new (M) Matrix3x4<T>(NoInit);
        view->View(eyePt, zAxis, upVec);
        M[3][0] = 0;
        M[3][1] = 0;
        M[3][2] = 0;
        M[3][3] = 1;
    }

    void ViewRH(const Point3<T>& eyePt, const Point3<T>& lookAtPt, const Point3<T>& upVec)
    {
        Point3<T> zAxis = (eyePt - lookAtPt);
        zAxis.Normalize();
        View(eyePt, zAxis, upVec);
    }

    T& Tx() { return M[0][3]; }
    T& Ty() { return M[1][3]; }
    T& Tz() { return M[2][3]; }
};

// src: PDB 1.10.155 (the 3x4 matrix's constructor from a 4x4 matrix: the upper three rows)
template <class T>
inline Matrix3x4<T>::Matrix3x4(const Matrix4x4<T>& m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];

    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];

    M[2][0] = m.M[2][0];
    M[2][1] = m.M[2][1];
    M[2][2] = m.M[2][2];
    M[2][3] = m.M[2][3];
}
}

// src: PDB 1.10.155 (class template, member pObject)
template <class T>
class Ptr
{
public:
    T* pObject;
};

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

// src: PDB 1.10.155 (class, the virtual slots up to SetMatrix3D; their classes are named by the slots)
class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const = 0;
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    virtual void SetMatrix(const Render::Matrix2x4<float>&);
    virtual const Render::Matrix3F& GetMatrix3D() const;
    virtual void SetMatrix3D(const Render::Matrix3F&);
};

// src: PDB 1.10.155 (class, base); the members after the base are not used here
class DisplayObject : public DisplayObjectBase
{
};

namespace AS3
{
class Object;
class Traits;
class Multiname;
class AbsoluteIndex;
class CheckResult;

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

// src: PDB 1.10.155 (class template, member pObject, GetPtr)
template <class T>
class SPtr
{
public:
    T* GetPtr() const { return pObject; }

    T* pObject;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor from nothing, the destructor, the kind
// enumerators, GetKind, SetKind, AsNumber, Assign from a number, the weak-reference and kind helpers, Release,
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

    Value() : Flags(0), Bonus() {}
    ~Value() { Release(); }

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    double AsNumber() const { return value.VNumber; }

    void Assign(double v)
    {
        Release();
        SetKind(kNumber);
        value = v;
    }

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        void* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructor from a number)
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
        VU(double v) { VNumber = v; }

        double VNumber;
        VStruct VS;
    };

    bool IsRefCounted() const { return GetKind() > kClassTraits; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void SetKind(KindType v) { Flags = (Flags & ~0x1fu) | static_cast<unsigned long>(v); }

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

// src: PDB 1.10.155 (class, ThrowUninitializedError (the map's name for the call the PDB names ThrowTypeError)); the members are gaps
class VM
{
public:
    // src: PDB 1.10.155 (enumeration, the convert-null-to-object error)
    enum ErrorID
    {
        eConvertNullToObjectError = 0x3f1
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
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public AS3::Object
{
};
}

namespace fl_geom
{
// src: PDB 1.10.155 (class, base, members x, y, z and w)
class Vector3D : public fl::Object
{
public:
    double x;
    double y;
    double z;
    double w;
};

// src: PDB 1.10.155 (class, base, members mat4 and pDispObj, pointAt)
class Matrix3D : public fl::Object
{
public:
    void pointAt(const Value& result, Vector3D* pos, Vector3D* at, Vector3D* up);

    Render::Matrix4x4<double> mat4;
    GFx::DisplayObject* pDispObj;
};

// written after the Scaleform GFx 4.3 source: a missing position throws the conversion error; the position, the
// look-at point (default 0, 1, 0) and the up vector (default 0, 0, 1) are taken as double points, the matrix
// becomes the right-handed view matrix for them, and when a display object is attached it is given the matrix as
// a float matrix
void Matrix3D::pointAt(const Value& result, Vector3D* pos, Vector3D* at, Vector3D* up)
{
    if (!pos)
    {
        return GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
    }

    Render::Point3<double> posd(pos->x, pos->y, pos->z);
    Render::Point3<double> atd = at ? Render::Point3<double>(at->x, at->y, at->z) : Render::Point3<double>(0, 1, 0);
    Render::Point3<double> upd = up ? Render::Point3<double>(up->x, up->y, up->z) : Render::Point3<double>(0, 0, 1);

    mat4.ViewRH(posd, atd, upd);
    if (pDispObj)
    {
        Render::Matrix3F m(mat4);
        pDispObj->SetMatrix3D(m);
    }
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_pointAt

// @f4 0x1423d25c0  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.cpp:128
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_positionGet_SPtr {
namespace Scaleform {
class StringDataPtr {
    const char* pData;
    size_t Size;

public:
    template <size_t N> StringDataPtr(const char (&string)[N]) : pData(string), Size(N - 1) {}
};

namespace GFx {
namespace AS3 {
class Value;
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

class Value {
    enum KindType {
        kNumber = 4,
        kLastPrimitive = 9,
        KindMask = 0x1f,
        WeakRefShift = 9
    };
    union Payload {
        double Number;
        struct {
            void* First;
            void* Second;
        } Closure;
        explicit Payload(double number) : Number(number) {}
    };
    unsigned Flags;
    void* pWeakProxy;
    Payload Data;

    void ReleaseWeakRef();

public:
    Value(double number) : Flags(kNumber), pWeakProxy(nullptr), Data(number) {}
    ~Value()
    {
        const unsigned flags = Flags;
        if (static_cast<KindType>(flags & KindMask) > kLastPrimitive) {
            const unsigned char refFlags = static_cast<unsigned char>(flags >> WeakRefShift);
            if (refFlags & 1)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

class Object;
class Class;
class VMAppDomain;
template <class T> class SPtr {
    T* pObject;
};
class ASVM {
    bool _constructInstance(SPtr<Object>& result, Object* type, unsigned argc, const Value* argv);

public:
    template <class T> bool ConstructInstance(SPtr<T>& result, Class* type, unsigned argc, const Value* argv)
    {
        return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), reinterpret_cast<Object*>(type), argc, argv);
    }
};
class VM : public ASVM {
    char unidentifiedVMState[0x1a0];
    VMAppDomain* pCurrentAppDomain;

public:
    Class* GetClass(const StringDataPtr& name, VMAppDomain& domain);
    VMAppDomain& GetCurrentAppDomain() const { return *pCurrentAppDomain; }
};

namespace InstanceTraits {
class Traits {
    char unidentifiedTraits[0x80];
    VM* pVM;

public:
    VM& GetVM() const { return *pVM; }
};
}

namespace Instances {
namespace fl_geom {
class Vector3D;
class Matrix3D {
    char unidentifiedObjectPrefix[0x28];
    InstanceTraits::Traits* pTraits;
    char unidentifiedObjectSuffix[0x10];
    double Matrix[4][4];

public:
    void positionGet(SPtr<Vector3D>& result);
};

// src: PC_PDB_2019 0x1423d25c0
void Matrix3D::positionGet(SPtr<Vector3D>& result)
{
    const double pixelsPerTwip = 0.05;
    Value params[4] = {
        Matrix[0][3] * pixelsPerTwip,
        Matrix[1][3] * pixelsPerTwip,
        Matrix[2][3] * pixelsPerTwip,
        0.0
    };
    VM& vm = pTraits->GetVM();
    Class* vectorType = vm.GetClass("flash.geom.Vector3D", vm.GetCurrentAppDomain());
    vm.ConstructInstance(result, vectorType, 4, params);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_positionGet_SPtr

// @f4 0x1423d28b0  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.cpp:383
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_prepend {
// src: PC_PDB_2019 0x1423d28b0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix3x4Data
        {
        public:
            T M[3][4];
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, NoInitType, constructors, Set, assignment)
        template <class T>
        class Matrix3x4 : public Matrix3x4Data<T>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            explicit Matrix3x4(NoInitType) {}
            Matrix3x4(const Matrix3x4& other) { *this = other; }

            void Set(const T* values, int length) { memcpy(this->M, values, length * sizeof(T)); }
            void Set(const Matrix3x4& other) { Set(&other.M[0][0], 12); }

            const Matrix3x4& operator=(const Matrix3x4& other)
            {
                Set(other);
                return *this;
            }
        };

        typedef Matrix3x4<float> Matrix3F;

        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix4x4Data
        {
        public:
            T M[4][4];
        };

        // src: PDB 1.10.155 (base, Append, conversion to the float 3x4 form)
        template <class T>
        class Matrix4x4 : public Matrix4x4Data<T>
        {
        public:
            void Prepend(const Matrix4x4& other);

            // the top three rows, narrowed to float
            operator Matrix3F()
            {
                Matrix3F narrow(Matrix3F::NoInit);
                narrow.M[0][0] = static_cast<float>(this->M[0][0]);
                narrow.M[0][1] = static_cast<float>(this->M[0][1]);
                narrow.M[0][2] = static_cast<float>(this->M[0][2]);
                narrow.M[0][3] = static_cast<float>(this->M[0][3]);
                narrow.M[1][0] = static_cast<float>(this->M[1][0]);
                narrow.M[1][1] = static_cast<float>(this->M[1][1]);
                narrow.M[1][2] = static_cast<float>(this->M[1][2]);
                narrow.M[1][3] = static_cast<float>(this->M[1][3]);
                narrow.M[2][0] = static_cast<float>(this->M[2][0]);
                narrow.M[2][1] = static_cast<float>(this->M[2][1]);
                narrow.M[2][2] = static_cast<float>(this->M[2][2]);
                narrow.M[2][3] = static_cast<float>(this->M[2][3]);
                return narrow;
            }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, Release)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (virtual slot SetMatrix3D)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void SetMatrix3D(const Render::Matrix3F& matrix);
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (ErrorID value, Error with members and constructor)
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 0x3f1
                };

                class Error
                {
                public:
                    Error(ErrorID code, VM& machine);

                    ErrorID ID;
                    ASString Message;
                };

                void ThrowUninitializedError(const Error& error);   // the source calls ThrowTypeError here; the map gives this address the name ThrowUninitializedError
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                Traits* pTraits;
                uint8_t unknown030[0x10];
            };

            class Value;

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members, GetMatrix3D, prepend)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        Render::Matrix4x4<double>& GetMatrix3D() { return mat4; }
                        void prepend(const Value& result, Matrix3D* lhs);

                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    void Matrix3D::prepend(const Value& result, Matrix3D* rhs)
                    {
                        if (!rhs)
                        {
                            return GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
                        }

                        // fold the other matrix in, then hand the new one to a display object bound to us
                        mat4.Prepend(rhs->GetMatrix3D());
                        if (pDispObj)
                        {
                            Render::Matrix3F m(mat4);
                            pDispObj->SetMatrix3D(m);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_prepend

// @f4 0x1423d4000  Scaleform/gfx/as3/obj/geom/as3_obj_geom_perspectiveprojection.cpp:144
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_toMatrix3D_SPtr {
// src: PC_PDB_2019 0x1423d4000 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, member M)
        template <class T>
        struct Matrix4x4Data
        {
            T M[4][4];
        };

        // src: PDB 1.10.155 (class template, base, the constructor from nothing, SetIdentity, Clear, operator[], Scaling)
        template <class T>
        class Matrix4x4 : public Matrix4x4Data<T>
        {
        public:
            Matrix4x4() { SetIdentity(); }

            void SetIdentity();

            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void Set(const T* values, int total) { memcpy(this->M, values, total * sizeof(T)); }
            void Set(const Matrix4x4& other) { Set(&other.M[0][0], 16); }

            const Matrix4x4& operator=(const Matrix4x4& other)
            {
                Set(other);
                return *this;
            }

            T operator[](int place) const { return Data()[place]; }

            static Matrix4x4<T> Scaling(T xScale, T yScale, T zScale);

        private:
            const T* Data() const { return &this->M[0][0]; }
        };

        template <class T>
        inline void Matrix4x4<T>::SetIdentity()
        {
            Clear();

            this->M[0][0] = 1;
            this->M[1][1] = 1;
            this->M[2][2] = 1;
            this->M[3][3] = 1;
        }

        template <class T>
        Matrix4x4<T> Matrix4x4<T>::Scaling(T xScale, T yScale, T zScale)
        {
            Matrix4x4<T> scaled;
            scaled.M[0][0] = xScale;
            scaled.M[1][1] = yScale;
            scaled.M[2][2] = zScale;
            return scaled;
        }

        typedef Matrix4x4<float> Matrix4F;

        // src: PDB 1.10.155 (class template RectData, members x1, y1, x2 and y2; the float specialization is aligned to 16)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template <>
        struct RectData<float>
        {
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (class template, base RectData, Width)
        template <class T>
        struct Rect : public RectData<T>
        {
            T Width() const { return this->x2 - this->x1; }
        };

        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (function template TwipsToPixels and its instances); twenty twips to the pixel
        template <typename T>
        T TwipsToPixels(T x)
        {
            return T(x * T(0.05));
        }
    }

    using Render::TwipsToPixels;

    namespace GFx
    {
        struct ASStringNode;

        // src: PDB 1.10.155 (class, member VisibleFrameRect, GetVisibleFrameRectInTwips); the members before it are one gap
        class MovieImpl
        {
        public:
            const Render::RectF& GetVisibleFrameRectInTwips() const { return VisibleFrameRect; }

        private:
            unsigned char unknown000[0xf0];
            Render::RectF VisibleFrameRect;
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

        // src: PDB 1.10.155 (class, members pASRoot and the rest as gaps, GetMovieImpl)
        class DisplayObject
        {
        public:
            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }

        private:
            unsigned char unknown000[0x20];
            ASMovieRootBase* pASRoot;
            unsigned char unknown028[0x68];
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class Class;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, the first three virtual slots, the reference count word)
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

            // src: PDB 1.10.155 (class template, member pObject, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member pWeakProxy of the extra word)
            class WeakProxy;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructor from nothing, the destructor, the kind
            // enumerators, GetKind, SetKind, SetNumber, the weak-reference and kind helpers, Release, ReleaseInternal, ReleaseWeakRef)
            class Value
            {
            public:
                typedef double Number;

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
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 0x10,
                    kVTableIndClosure = 0x11
                };

                Value() : Flags(0), Bonus() {}
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                void SetNumber(Number number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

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
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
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

                void SetKind(KindType kind) { Flags = (Flags & ~0x1fu) | static_cast<unsigned long>(kind); }

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();

                void ReleaseWeakRef();

                // the library declares Release force-inlined
                __forceinline void Release()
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

            // src: PDB 1.10.155 (class, ConstructBuiltinObject over constructBuiltinObject); the members are a gap
            class VM
            {
            public:
                template <class T>
                CheckResult ConstructBuiltinObject(SPtr<T>& object, const char* className, unsigned argCount = 0, const Value* argValues = 0)
                {
                    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(object), className, argCount, argValues);
                }

            private:
                CheckResult constructBuiltinObject(SPtr<Object>& object, const char* className, unsigned argCount, const Value* argValues);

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

            // src: PDB 1.10.155 (class, base, member pTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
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
                    class Matrix3D;

                    // src: PDB 1.10.155 (class, base, members focalLength, fieldOfView and pDispObj, toMatrix3D); the projection center before them is one gap
                    class PerspectiveProjection : public fl::Object
                    {
                    public:
                        void toMatrix3D(SPtr<Matrix3D>& result);

                    private:
                        unsigned char unknown040[0x8];
                        double focalLength;
                        double fieldOfView;
                        GFx::DisplayObject* pDispObj;
                    };

                    // written after the Scaleform GFx 4.3 source's structure (own words): the matrix a perspective projection prints
                    // out in Flash: the focal length (given, or worked out from the display width and the field of view) on the first
                    // two diagonal places, one in the last row's third place and zero in its last place, handed to the script's
                    // Matrix3D as sixteen numbers
                    void PerspectiveProjection::toMatrix3D(SPtr<Matrix3D>& result)
                    {
                        Render::Matrix4F mat4;
                        float widthInPixels;

                        if (pDispObj)
                        {
                            const Render::RectF& frame = pDispObj->GetMovieImpl()->GetVisibleFrameRectInTwips();
                            widthInPixels = TwipsToPixels(fabsf(frame.Width()));
                        }
                        else
                            widthInPixels = 500;

                        float fieldOfViewInRadians = (float)(double(fieldOfView) * (3.14159265358979323846) / (double(180.0)));
                        float halfWidth = widthInPixels * .5f;
                        float viewDistance = (focalLength == 0) ? (halfWidth / tanf(fieldOfViewInRadians / 2.f)) : (float)focalLength;

                        mat4 = Render::Matrix4F::Scaling(viewDistance, viewDistance, 1);
                        mat4.M[3][2] = 1;
                        mat4.M[3][3] = 0;

                        Value args[16];
                        int element;
                        for (element = 0; element < 16; element++)
                            args[element].SetNumber(mat4[element]);

                        GetVM().ConstructBuiltinObject(result, "flash.geom.Matrix3D", 16, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_toMatrix3D_SPtr

// @f4 0x1423d6f10  Scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle.cpp:444
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_union {
// src: PC_PDB_2019 0x1423d6f10 (function name, parameter names)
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
                    // isEmpty, union_): the ActionScript Rectangle
                    class Rectangle : public Object
                    {
                    public:
                        double GetX() const { return x; }
                        double GetY() const { return y; }
                        double GetWidth() const { return width; }
                        double GetHeight() const { return height; }

                        void isEmpty(bool& result)
                        {
                            if (width <= 0 || height <= 0)
                                result = true;
                            else
                                result = false;
                        }
                        void union_(SPtr<Rectangle>& result, Rectangle* toUnion);

                        double height;
                        double width;
                        double x;
                        double y;
                    };

                    // written after the Scaleform GFx 4.3 source: a missing argument throws the conversion error; when the
                    // other rectangle is empty the result is this one, when this one is empty it is the other one; otherwise
                    // the smaller left and top and the larger right and bottom edges make the new rectangle; each is made by
                    // the builtin Rectangle class from four numbers
                    void Rectangle::union_(SPtr<Rectangle>& result, Rectangle* toUnion)
                    {
                        if (!toUnion)
                        {
                            return GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
                        }
                        bool res;
                        toUnion->isEmpty(res);
                        if (res)
                        {
                            Value args[] = {Value(x), Value(y), Value(width), Value(height)};
                            return GetVM().ConstructBuiltinObject(result, "flash.geom.Rectangle", 4, args).DoNotCheck();
                        }

                        isEmpty(res);
                        if (res)
                        {
                            Value args[] = {Value(toUnion->GetX()), Value(toUnion->GetY()), Value(toUnion->GetWidth()), Value(toUnion->GetHeight())};
                            return GetVM().ConstructBuiltinObject(result, "flash.geom.Rectangle", 4, args).DoNotCheck();
                        }

                        Value::Number x1 = x;
                        Value::Number y1 = y;
                        Value::Number right1 = x + width;
                        Value::Number bottom1 = y + height;
                        Value::Number x2 = toUnion->GetX();
                        Value::Number y2 = toUnion->GetY();
                        Value::Number right2 = x2 + toUnion->GetWidth();
                        Value::Number bottom2 = y2 + toUnion->GetHeight();

                        Value::Number x3, y3, bottom3, right3;

                        x3 = x1 > x2 ? x2 : x1;
                        right3 = right1 > right2 ? right1 : right2;
                        y3 = y1 > y2 ? y2 : y1;
                        bottom3 = bottom1 > bottom2 ? bottom1 : bottom2;

                        Value args[] = {Value(x3), Value(y3), Value(right3 - x3), Value(bottom3 - y3)};
                        GetVM().ConstructBuiltinObject(result, "flash.geom.Rectangle", 4, args).DoNotCheck();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_union
