#include "f4_common.h"
#include <string.h>

// src: PC_PDB_2019 0x1423cc980 (function name, class names)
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
            void Append(const Matrix4x4& other);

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
                    // src: PDB 1.10.155 (base, members, GetMatrix3D, append)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        Render::Matrix4x4<double>& GetMatrix3D() { return mat4; }
                        void append(const Value& result, Matrix3D* lhs);

                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    void Matrix3D::append(const Value& result, Matrix3D* lhs)
                    {
                        if (!lhs)
                        {
                            return GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM()));
                        }

                        // fold the other matrix in, then hand the new one to a display object bound to us
                        mat4.Append(lhs->GetMatrix3D());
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
