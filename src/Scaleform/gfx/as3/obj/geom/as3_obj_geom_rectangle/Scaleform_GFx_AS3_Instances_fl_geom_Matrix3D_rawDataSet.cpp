#include "f4_common.h"

// src: PC_PDB_2019 0x1423d37b0 (function name, parameter names, locals v and m)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    template <class T>
    class Ptr;

    namespace Render
    {
        // src: PDB 1.10.155 (function template Scaleform::Render::PixelsToTwips<T>: the value scaled by 20)
        template <class T>
        T PixelsToTwips(T x) { return T(x * T(20.)); }

        template <class T>
        class Matrix4x4;
        template <class T>
        class Matrix2x4;
        class TreeNode;

        namespace ContextImpl
        {
            class Context;
        }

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
            Matrix3x4(const Matrix3x4& mat) { *this = mat; }

            const Matrix3x4& operator=(const Matrix3x4& m)
            {
                Set(m);
                return *this;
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

            T* Data() { return reinterpret_cast<T*>(M); }
            void Transpose();

            T& Tx() { return M[0][3]; }
            T& Ty() { return M[1][3]; }
            T& Tz() { return M[2][3]; }
        };
    }

    // src: PDB 1.10.155 (class template, member pObject)
    template <class T>
    class Ptr
    {
    public:
        T* pObject;
    };

    // src: PDB 1.10.155 (class template ArrayDH, members Data and Size, GetSize, the element access)
    template <class T>
    class ArrayDH
    {
    public:
        unsigned long long GetSize() const { return Size; }
        const T& operator[](unsigned long long i) const { return Data[i]; }

        T* Data;
        unsigned long long Size;
        unsigned char unknown010[0x10];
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

            // src: PDB 1.10.155 (class template, the array base and the double array V, GetSize, Get); the array base is one gap
            template <class T>
            class VectorBase
            {
            public:
                unsigned long GetSize() const { return static_cast<unsigned long>(ValueA.GetSize()); }

                void Get(unsigned long ind, Value& v) const
                {
                    if (ind < GetSize())
                        v.Assign(ValueA[ind]);
                }

            private:
                unsigned char unknown000[0x18];
                ArrayDH<T> ValueA;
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

                namespace fl_vec
                {
                    // src: PDB 1.10.155 (class, base, member V, Get)
                    class Vector_double : public fl::Object
                    {
                    public:
                        void Get(unsigned long ind, Value& v) const { V.Get(ind, v); }

                    private:
                        VectorBase<double> V;
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members mat4 and pDispObj, rawDataSet)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void rawDataSet(const Value& result, fl_vec::Vector_double* value);

                        Render::Matrix4x4<double> mat4;
                        GFx::DisplayObject* pDispObj;
                    };

                    // written after the Scaleform GFx 4.3 source: a missing vector is a null conversion error; otherwise the sixteen numbers
                    // are read into the matrix (a number-less read leaves the value as it was), the matrix is transposed (Flash's layout is
                    // the transpose of ours), its translation goes from pixels to twips, and when a display object is attached it is given the
                    // matrix as a float matrix
                    void Matrix3D::rawDataSet(const Value& result, fl_vec::Vector_double* value)
                    {
                        if (!value)
                            return GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM()));

                        int i;
                        for (i = 0; i < 16; i++)
                        {
                            Value v;
                            value->Get(i, v);
                            mat4.Data()[i] = v.AsNumber();
                        }

                        mat4.Transpose();

                        mat4.Tx() = Render::PixelsToTwips(mat4.Tx());
                        mat4.Ty() = Render::PixelsToTwips(mat4.Ty());
                        mat4.Tz() = Render::PixelsToTwips(mat4.Tz());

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
