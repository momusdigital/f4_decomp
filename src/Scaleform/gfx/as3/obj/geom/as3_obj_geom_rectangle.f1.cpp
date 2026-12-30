// Functions of Scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <math.h>

// @f4 0x1423c9830  Scaleform/render/Render_Matrix2x4.h:847
namespace ns_Scaleform_Render_Matrix2x4_double_Append_NonOpt {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Matrix2x4.h line 838 (Matrix2x4<T>::Append_NonOpt)
// src: PC_PDB_2019 0x1423c9830
namespace Scaleform {
namespace Render {

template<typename T> class Matrix2x4
{
public:
    Matrix2x4() {}
    Matrix2x4(const Matrix2x4& src)
    {
        M[0][0] = src.M[0][0]; M[0][1] = src.M[0][1]; M[0][2] = src.M[0][2]; M[0][3] = src.M[0][3];
        M[1][0] = src.M[1][0]; M[1][1] = src.M[1][1]; M[1][2] = src.M[1][2]; M[1][3] = src.M[1][3];
    }
    Matrix2x4& operator=(const Matrix2x4& src)
    {
        M[0][0] = src.M[0][0]; M[0][1] = src.M[0][1]; M[0][2] = src.M[0][2]; M[0][3] = src.M[0][3];
        M[1][0] = src.M[1][0]; M[1][1] = src.M[1][1]; M[1][2] = src.M[1][2]; M[1][3] = src.M[1][3];
        return *this;
    }
    Matrix2x4& Append_NonOpt(const Matrix2x4<T>& m);

    T M[2][4];
};

template<typename T>
Matrix2x4<T>& Matrix2x4<T>::Append_NonOpt(const Matrix2x4<T>& m)
{
    Matrix2x4 t = *this;
    M[0][0] = m.M[0][0] * t.M[0][0] + m.M[0][1] * t.M[1][0];
    M[1][0] = m.M[1][0] * t.M[0][0] + m.M[1][1] * t.M[1][0];
    M[0][1] = m.M[0][0] * t.M[0][1] + m.M[0][1] * t.M[1][1];
    M[1][1] = m.M[1][0] * t.M[0][1] + m.M[1][1] * t.M[1][1];
    M[0][2] = 0;
    M[1][2] = 0;
    M[0][3] = m.M[0][0] * t.M[0][3] + m.M[0][1] * t.M[1][3] + m.M[0][3];
    M[1][3] = m.M[1][0] * t.M[0][3] + m.M[1][1] * t.M[1][3] + m.M[1][3];
    return *this;
}

template Matrix2x4<double>& Matrix2x4<double>::Append_NonOpt(const Matrix2x4<double>& m);

} // Render
} // Scaleform
}   // namespace ns_Scaleform_Render_Matrix2x4_double_Append_NonOpt

// @f4 0x1423ccb60  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.cpp:234
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_appendRotation {
// src: PC_PDB_2019 0x1423ccb60 (function name)
// src: PDB 1.10.155 (class, member, method, enumerator, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class Element>
        class Matrix2x4;
        class TreeNode;

        namespace ContextImpl
        {
            class Context;
        }

        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member). The float form's rows start on a 16-byte boundary, as the library declares it for
        // its SIMD builds.
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set)
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Matrix3x4(NoInitType) {}
            Matrix3x4(const Matrix3x4& mat) { *this = mat; }

            const Matrix3x4& operator=(const Matrix3x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
        };

        // src: PDB 1.10.155 (members, constructors, SetPoint, assignment and their parameters)
        template <class Element>
        class Point3
        {
        public:
            Point3() {}
            Point3(Element x2, Element y2, Element z2) { SetPoint(x2, y2, z2); }
            Point3(const Point3& pt) { SetPoint(pt); }

            void SetPoint(Element x2, Element y2, Element z2)
            {
                x = x2;
                y = y2;
                z = z2;
            }

            void SetPoint(const Point3& pt) { SetPoint(pt.x, pt.y, pt.z); }

            const Point3& operator=(const Point3& pt)
            {
                SetPoint(pt);
                return *this;
            }

            Element x;
            Element y;
            Element z;
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear, Translation,
        // MultiplyMatrix, MultiplyMatrix_NonOpt and its parameters, Rotation and its parameters, Append and Prepend
        // with their parameter and local, the conversion to Matrix3x4<float>)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Matrix4x4() { SetIdentity(); }
            Matrix4x4(const Matrix4x4& mat) { *this = mat; }
            Matrix4x4(const Matrix4x4& m1, const Matrix4x4& m2) { MultiplyMatrix(m1, m2); }

            const Matrix4x4& operator=(const Matrix4x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix4x4& mat) { Set(&mat.M[0][0], 16); }
            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
                this->M[3][3] = 1;
            }

            // MultiplyMatrix_NonOpt and both Rotations are defined here in the class; the game's code calls their
            // out-of-line copies (src: PC_PDB_2019 0x1423cb0b0, 0x1423cb890, 0x1423cb730).
            void MultiplyMatrix(const Matrix4x4& m1, const Matrix4x4& m2) { MultiplyMatrix_NonOpt(m1, m2); }

            // this = m1 * m2
            void MultiplyMatrix_NonOpt(const Matrix4x4& m1, const Matrix4x4& m2)
            {
                this->M[0][0] = m1.M[0][0] * m2.M[0][0] + m1.M[0][1] * m2.M[1][0] + m1.M[0][2] * m2.M[2][0] + m1.M[0][3] * m2.M[3][0];
                this->M[0][1] = m1.M[0][0] * m2.M[0][1] + m1.M[0][1] * m2.M[1][1] + m1.M[0][2] * m2.M[2][1] + m1.M[0][3] * m2.M[3][1];
                this->M[0][2] = m1.M[0][0] * m2.M[0][2] + m1.M[0][1] * m2.M[1][2] + m1.M[0][2] * m2.M[2][2] + m1.M[0][3] * m2.M[3][2];
                this->M[0][3] = m1.M[0][0] * m2.M[0][3] + m1.M[0][1] * m2.M[1][3] + m1.M[0][2] * m2.M[2][3] + m1.M[0][3] * m2.M[3][3];

                this->M[1][0] = m1.M[1][0] * m2.M[0][0] + m1.M[1][1] * m2.M[1][0] + m1.M[1][2] * m2.M[2][0] + m1.M[1][3] * m2.M[3][0];
                this->M[1][1] = m1.M[1][0] * m2.M[0][1] + m1.M[1][1] * m2.M[1][1] + m1.M[1][2] * m2.M[2][1] + m1.M[1][3] * m2.M[3][1];
                this->M[1][2] = m1.M[1][0] * m2.M[0][2] + m1.M[1][1] * m2.M[1][2] + m1.M[1][2] * m2.M[2][2] + m1.M[1][3] * m2.M[3][2];
                this->M[1][3] = m1.M[1][0] * m2.M[0][3] + m1.M[1][1] * m2.M[1][3] + m1.M[1][2] * m2.M[2][3] + m1.M[1][3] * m2.M[3][3];

                this->M[2][0] = m1.M[2][0] * m2.M[0][0] + m1.M[2][1] * m2.M[1][0] + m1.M[2][2] * m2.M[2][0] + m1.M[2][3] * m2.M[3][0];
                this->M[2][1] = m1.M[2][0] * m2.M[0][1] + m1.M[2][1] * m2.M[1][1] + m1.M[2][2] * m2.M[2][1] + m1.M[2][3] * m2.M[3][1];
                this->M[2][2] = m1.M[2][0] * m2.M[0][2] + m1.M[2][1] * m2.M[1][2] + m1.M[2][2] * m2.M[2][2] + m1.M[2][3] * m2.M[3][2];
                this->M[2][3] = m1.M[2][0] * m2.M[0][3] + m1.M[2][1] * m2.M[1][3] + m1.M[2][2] * m2.M[2][3] + m1.M[2][3] * m2.M[3][3];

                this->M[3][0] = m1.M[3][0] * m2.M[0][0] + m1.M[3][1] * m2.M[1][0] + m1.M[3][2] * m2.M[2][0] + m1.M[3][3] * m2.M[3][0];
                this->M[3][1] = m1.M[3][0] * m2.M[0][1] + m1.M[3][1] * m2.M[1][1] + m1.M[3][2] * m2.M[2][1] + m1.M[3][3] * m2.M[3][1];
                this->M[3][2] = m1.M[3][0] * m2.M[0][2] + m1.M[3][1] * m2.M[1][2] + m1.M[3][2] * m2.M[2][2] + m1.M[3][3] * m2.M[3][2];
                this->M[3][3] = m1.M[3][0] * m2.M[0][3] + m1.M[3][1] * m2.M[1][3] + m1.M[3][2] * m2.M[2][3] + m1.M[3][3] * m2.M[3][3];

            }

            static Matrix4x4 Translation(Element tX, Element tY, Element tZ)
            {
                Matrix4x4 shifted;
                shifted.M[0][3] = tX;
                shifted.M[1][3] = tY;
                shifted.M[2][3] = tZ;
                return shifted;
            }

            static Matrix4x4 Rotation(Element angle, const Point3<Element>& axis)
            {
                Matrix4x4 turned;
                Element cosine = cosf((float)angle);
                Element sine = sinf((float)angle);
                Element versine = 1.0f - cosine;
                Element squareX = axis.x * axis.x;
                Element squareY = axis.y * axis.y;
                Element squareZ = axis.z * axis.z;
                Element versineXY = axis.x * axis.y * versine;
                Element versineXZ = axis.x * axis.z * versine;
                Element versineYZ = axis.y * axis.z * versine;
                Element sineX = axis.x * sine;
                Element sineY = axis.y * sine;
                Element sineZ = axis.z * sine;
                turned.M[0][0] = squareX * versine + cosine;
                turned.M[0][1] = versineXY - sineZ;
                turned.M[0][2] = versineXZ + sineY;
                turned.M[1][0] = versineXY + sineZ;
                turned.M[1][1] = squareY * versine + cosine;
                turned.M[1][2] = versineYZ - sineX;
                turned.M[2][0] = versineXZ - sineY;
                turned.M[2][1] = versineYZ + sineX;
                turned.M[2][2] = squareZ * versine + cosine;
                return turned;
            }

            // The rotation by angle about axis through pivot: move pivot to the origin, rotate, move it back.
            static Matrix4x4 Rotation(Element angle, const Point3<Element>& axis, const Point3<Element>& pivot)
            {
                return Matrix4x4(Translation(-pivot.x, -pivot.y, -pivot.z),
                                 Matrix4x4(Rotation(angle, axis), Translation(pivot.x, pivot.y, pivot.z)));
            }

            // this = matrixA * this
            void Append(const Matrix4x4& matrixA)
            {
                Matrix4x4 matrixThis = *this;
                MultiplyMatrix(matrixA, matrixThis);
            }

            // this = this * matrixA
            void Prepend(const Matrix4x4& matrixA)
            {
                Matrix4x4 matrixThis = *this;
                MultiplyMatrix(matrixThis, matrixA);
            }
            // the upper three rows, in float
            operator Matrix3x4<float>()
            {
                Matrix3x4<float> narrowed(Matrix3x4<float>::NoInit);
                narrowed.M[0][0] = (float)this->M[0][0];
                narrowed.M[0][1] = (float)this->M[0][1];
                narrowed.M[0][2] = (float)this->M[0][2];
                narrowed.M[0][3] = (float)this->M[0][3];
                narrowed.M[1][0] = (float)this->M[1][0];
                narrowed.M[1][1] = (float)this->M[1][1];
                narrowed.M[1][2] = (float)this->M[1][2];
                narrowed.M[1][3] = (float)this->M[1][3];
                narrowed.M[2][0] = (float)this->M[2][0];
                narrowed.M[2][1] = (float)this->M[2][1];
                narrowed.M[2][2] = (float)this->M[2][2];
                narrowed.M[2][3] = (float)this->M[2][3];
                return narrowed;

            }
        };
    }

    template <class Element>
    class Ptr;

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0 to 5 and their names)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const = 0;
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
            virtual void SetMatrix(const Render::Matrix2x4<float>&);
            virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
            virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
        };

        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class): only its size is known here
                    class Object
                    {
                    private:
                        uint8_t unknown000[0x40];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members)
                    class Vector3D : public fl::Object
                    {
                    public:
                        double x;
                        double y;
                        double z;
                    };

                    // src: PDB 1.10.155 (class, base, members, appendRotation and its parameters)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void appendRotation(const Value& result, double degrees, Vector3D* axis, Vector3D* pivotPoint);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D.appendRotation(): the rotation by degrees about axis through pivotPoint
                    // (each the origin when not given) is appended (a point is transformed by the matrix first, then
                    // rotated); the display object the matrix belongs to, if any, takes the new matrix on.
                    void Matrix3D::appendRotation(const Value& result, double degrees, Vector3D* axis,
                                                  Vector3D* pivotPoint)
                    {
                        Render::Point3<double> sfaxis;
                        sfaxis = axis ? Render::Point3<double>(axis->x, axis->y, axis->z)
                                      : Render::Point3<double>(0, 0, 0);

                        Render::Point3<double> sfpivot;
                        sfpivot = pivotPoint ? Render::Point3<double>(pivotPoint->x, pivotPoint->y, pivotPoint->z)
                                             : Render::Point3<double>(0, 0, 0);

                        mat4.Append(Render::Matrix4x4<double>::Rotation(degrees * 3.14159265358979323846 / 180.0,
                                                                        sfaxis, sfpivot));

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
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_appendRotation

// @f4 0x1423ccdf0  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.cpp:253
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_appendScale {
// src: PC_PDB_2019 0x1423ccdf0 (function name)
// src: PDB 1.10.155 (class, member, method, enumerator, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class Element>
        class Matrix2x4;
        class TreeNode;

        namespace ContextImpl
        {
            class Context;
        }

        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member). The float form's rows start on a 16-byte boundary, as the library declares it for
        // its SIMD builds.
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set)
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Matrix3x4(NoInitType) {}
            Matrix3x4(const Matrix3x4& mat) { *this = mat; }

            const Matrix3x4& operator=(const Matrix3x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear,
        // MultiplyMatrix, MultiplyMatrix_NonOpt and its parameters, Scaling and its parameters, Append and Prepend
        // with their parameter and local, the conversion to Matrix3x4<float>)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Matrix4x4() { SetIdentity(); }
            Matrix4x4(const Matrix4x4& mat) { *this = mat; }

            const Matrix4x4& operator=(const Matrix4x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix4x4& mat) { Set(&mat.M[0][0], 16); }
            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
                this->M[3][3] = 1;
            }

            // MultiplyMatrix_NonOpt is defined here in the class; the game's code calls its out-of-line copy (src:
            // PC_PDB_2019 0x1423cb0b0).
            void MultiplyMatrix(const Matrix4x4& m1, const Matrix4x4& m2) { MultiplyMatrix_NonOpt(m1, m2); }

            // this = m1 * m2
            void MultiplyMatrix_NonOpt(const Matrix4x4& m1, const Matrix4x4& m2)
            {
                this->M[0][0] = m1.M[0][0] * m2.M[0][0] + m1.M[0][1] * m2.M[1][0] + m1.M[0][2] * m2.M[2][0] + m1.M[0][3] * m2.M[3][0];
                this->M[0][1] = m1.M[0][0] * m2.M[0][1] + m1.M[0][1] * m2.M[1][1] + m1.M[0][2] * m2.M[2][1] + m1.M[0][3] * m2.M[3][1];
                this->M[0][2] = m1.M[0][0] * m2.M[0][2] + m1.M[0][1] * m2.M[1][2] + m1.M[0][2] * m2.M[2][2] + m1.M[0][3] * m2.M[3][2];
                this->M[0][3] = m1.M[0][0] * m2.M[0][3] + m1.M[0][1] * m2.M[1][3] + m1.M[0][2] * m2.M[2][3] + m1.M[0][3] * m2.M[3][3];

                this->M[1][0] = m1.M[1][0] * m2.M[0][0] + m1.M[1][1] * m2.M[1][0] + m1.M[1][2] * m2.M[2][0] + m1.M[1][3] * m2.M[3][0];
                this->M[1][1] = m1.M[1][0] * m2.M[0][1] + m1.M[1][1] * m2.M[1][1] + m1.M[1][2] * m2.M[2][1] + m1.M[1][3] * m2.M[3][1];
                this->M[1][2] = m1.M[1][0] * m2.M[0][2] + m1.M[1][1] * m2.M[1][2] + m1.M[1][2] * m2.M[2][2] + m1.M[1][3] * m2.M[3][2];
                this->M[1][3] = m1.M[1][0] * m2.M[0][3] + m1.M[1][1] * m2.M[1][3] + m1.M[1][2] * m2.M[2][3] + m1.M[1][3] * m2.M[3][3];

                this->M[2][0] = m1.M[2][0] * m2.M[0][0] + m1.M[2][1] * m2.M[1][0] + m1.M[2][2] * m2.M[2][0] + m1.M[2][3] * m2.M[3][0];
                this->M[2][1] = m1.M[2][0] * m2.M[0][1] + m1.M[2][1] * m2.M[1][1] + m1.M[2][2] * m2.M[2][1] + m1.M[2][3] * m2.M[3][1];
                this->M[2][2] = m1.M[2][0] * m2.M[0][2] + m1.M[2][1] * m2.M[1][2] + m1.M[2][2] * m2.M[2][2] + m1.M[2][3] * m2.M[3][2];
                this->M[2][3] = m1.M[2][0] * m2.M[0][3] + m1.M[2][1] * m2.M[1][3] + m1.M[2][2] * m2.M[2][3] + m1.M[2][3] * m2.M[3][3];

                this->M[3][0] = m1.M[3][0] * m2.M[0][0] + m1.M[3][1] * m2.M[1][0] + m1.M[3][2] * m2.M[2][0] + m1.M[3][3] * m2.M[3][0];
                this->M[3][1] = m1.M[3][0] * m2.M[0][1] + m1.M[3][1] * m2.M[1][1] + m1.M[3][2] * m2.M[2][1] + m1.M[3][3] * m2.M[3][1];
                this->M[3][2] = m1.M[3][0] * m2.M[0][2] + m1.M[3][1] * m2.M[1][2] + m1.M[3][2] * m2.M[2][2] + m1.M[3][3] * m2.M[3][2];
                this->M[3][3] = m1.M[3][0] * m2.M[0][3] + m1.M[3][1] * m2.M[1][3] + m1.M[3][2] * m2.M[2][3] + m1.M[3][3] * m2.M[3][3];

            }

            static Matrix4x4 Scaling(Element sX, Element sY, Element sZ)
            {
                Matrix4x4 scaled;
                scaled.M[0][0] = sX;
                scaled.M[1][1] = sY;
                scaled.M[2][2] = sZ;
                return scaled;
            }

            // this = matrixA * this
            void Append(const Matrix4x4& matrixA)
            {
                Matrix4x4 matrixThis = *this;
                MultiplyMatrix(matrixA, matrixThis);
            }

            // this = this * matrixA
            void Prepend(const Matrix4x4& matrixA)
            {
                Matrix4x4 matrixThis = *this;
                MultiplyMatrix(matrixThis, matrixA);
            }
            // the upper three rows, in float
            operator Matrix3x4<float>()
            {
                Matrix3x4<float> narrowed(Matrix3x4<float>::NoInit);
                narrowed.M[0][0] = (float)this->M[0][0];
                narrowed.M[0][1] = (float)this->M[0][1];
                narrowed.M[0][2] = (float)this->M[0][2];
                narrowed.M[0][3] = (float)this->M[0][3];
                narrowed.M[1][0] = (float)this->M[1][0];
                narrowed.M[1][1] = (float)this->M[1][1];
                narrowed.M[1][2] = (float)this->M[1][2];
                narrowed.M[1][3] = (float)this->M[1][3];
                narrowed.M[2][0] = (float)this->M[2][0];
                narrowed.M[2][1] = (float)this->M[2][1];
                narrowed.M[2][2] = (float)this->M[2][2];
                narrowed.M[2][3] = (float)this->M[2][3];
                return narrowed;

            }
        };
    }

    template <class Element>
    class Ptr;

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0 to 5 and their names)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const = 0;
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
            virtual void SetMatrix(const Render::Matrix2x4<float>&);
            virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
            virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
        };

        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class): only its size is known here
                    class Object
                    {
                    private:
                        uint8_t unknown000[0x40];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members, appendScale and its parameters)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void appendScale(const Value& result, double xScale, double yScale, double zScale);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D.appendScale(): the scaling is appended (a point is transformed by the
                    // matrix first, then scaled); the display object the matrix belongs to, if any, takes the new
                    // matrix on.
                    void Matrix3D::appendScale(const Value& result, double xScale, double yScale, double zScale)
                    {
                        mat4.Append(Render::Matrix4x4<double>::Scaling(xScale, yScale, zScale));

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
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_appendScale

// @f4 0x1423cd050  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.cpp:266
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_appendTranslation {
// src: PC_PDB_2019 0x1423cd050 (function name)
// src: PDB 1.10.155 (class, member, method, enumerator, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class Element>
        class Matrix2x4;
        class TreeNode;

        namespace ContextImpl
        {
            class Context;
        }

        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member). The float form's rows start on a 16-byte boundary, as the library declares it for
        // its SIMD builds.
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set)
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Matrix3x4(NoInitType) {}
            Matrix3x4(const Matrix3x4& mat) { *this = mat; }

            const Matrix3x4& operator=(const Matrix3x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
        };

        // src: PDB 1.10.155 (function name and parameter): one pixel is 20 twips
        template <class Amount>
        Amount PixelsToTwips(Amount x)
        {
            return Amount(x * Amount(20.));
        }

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear,
        // MultiplyMatrix, MultiplyMatrix_NonOpt and its parameters, Translation and its parameters, Append and Prepend
        // with their parameter and local, the conversion to Matrix3x4<float>)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Matrix4x4() { SetIdentity(); }
            Matrix4x4(const Matrix4x4& mat) { *this = mat; }

            const Matrix4x4& operator=(const Matrix4x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix4x4& mat) { Set(&mat.M[0][0], 16); }
            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
                this->M[3][3] = 1;
            }

            // MultiplyMatrix_NonOpt is defined here in the class; the game's code calls its out-of-line copy (src:
            // PC_PDB_2019 0x1423cb0b0).
            void MultiplyMatrix(const Matrix4x4& m1, const Matrix4x4& m2) { MultiplyMatrix_NonOpt(m1, m2); }

            // this = m1 * m2
            void MultiplyMatrix_NonOpt(const Matrix4x4& m1, const Matrix4x4& m2)
            {
                this->M[0][0] = m1.M[0][0] * m2.M[0][0] + m1.M[0][1] * m2.M[1][0] + m1.M[0][2] * m2.M[2][0] + m1.M[0][3] * m2.M[3][0];
                this->M[0][1] = m1.M[0][0] * m2.M[0][1] + m1.M[0][1] * m2.M[1][1] + m1.M[0][2] * m2.M[2][1] + m1.M[0][3] * m2.M[3][1];
                this->M[0][2] = m1.M[0][0] * m2.M[0][2] + m1.M[0][1] * m2.M[1][2] + m1.M[0][2] * m2.M[2][2] + m1.M[0][3] * m2.M[3][2];
                this->M[0][3] = m1.M[0][0] * m2.M[0][3] + m1.M[0][1] * m2.M[1][3] + m1.M[0][2] * m2.M[2][3] + m1.M[0][3] * m2.M[3][3];

                this->M[1][0] = m1.M[1][0] * m2.M[0][0] + m1.M[1][1] * m2.M[1][0] + m1.M[1][2] * m2.M[2][0] + m1.M[1][3] * m2.M[3][0];
                this->M[1][1] = m1.M[1][0] * m2.M[0][1] + m1.M[1][1] * m2.M[1][1] + m1.M[1][2] * m2.M[2][1] + m1.M[1][3] * m2.M[3][1];
                this->M[1][2] = m1.M[1][0] * m2.M[0][2] + m1.M[1][1] * m2.M[1][2] + m1.M[1][2] * m2.M[2][2] + m1.M[1][3] * m2.M[3][2];
                this->M[1][3] = m1.M[1][0] * m2.M[0][3] + m1.M[1][1] * m2.M[1][3] + m1.M[1][2] * m2.M[2][3] + m1.M[1][3] * m2.M[3][3];

                this->M[2][0] = m1.M[2][0] * m2.M[0][0] + m1.M[2][1] * m2.M[1][0] + m1.M[2][2] * m2.M[2][0] + m1.M[2][3] * m2.M[3][0];
                this->M[2][1] = m1.M[2][0] * m2.M[0][1] + m1.M[2][1] * m2.M[1][1] + m1.M[2][2] * m2.M[2][1] + m1.M[2][3] * m2.M[3][1];
                this->M[2][2] = m1.M[2][0] * m2.M[0][2] + m1.M[2][1] * m2.M[1][2] + m1.M[2][2] * m2.M[2][2] + m1.M[2][3] * m2.M[3][2];
                this->M[2][3] = m1.M[2][0] * m2.M[0][3] + m1.M[2][1] * m2.M[1][3] + m1.M[2][2] * m2.M[2][3] + m1.M[2][3] * m2.M[3][3];

                this->M[3][0] = m1.M[3][0] * m2.M[0][0] + m1.M[3][1] * m2.M[1][0] + m1.M[3][2] * m2.M[2][0] + m1.M[3][3] * m2.M[3][0];
                this->M[3][1] = m1.M[3][0] * m2.M[0][1] + m1.M[3][1] * m2.M[1][1] + m1.M[3][2] * m2.M[2][1] + m1.M[3][3] * m2.M[3][1];
                this->M[3][2] = m1.M[3][0] * m2.M[0][2] + m1.M[3][1] * m2.M[1][2] + m1.M[3][2] * m2.M[2][2] + m1.M[3][3] * m2.M[3][2];
                this->M[3][3] = m1.M[3][0] * m2.M[0][3] + m1.M[3][1] * m2.M[1][3] + m1.M[3][2] * m2.M[2][3] + m1.M[3][3] * m2.M[3][3];

            }

            static Matrix4x4 Translation(Element tX, Element tY, Element tZ)
            {
                Matrix4x4 shifted;
                shifted.M[0][3] = tX;
                shifted.M[1][3] = tY;
                shifted.M[2][3] = tZ;
                return shifted;
            }

            // this = matrixA * this
            void Append(const Matrix4x4& matrixA)
            {
                Matrix4x4 matrixThis = *this;
                MultiplyMatrix(matrixA, matrixThis);
            }

            // this = this * matrixA
            void Prepend(const Matrix4x4& matrixA)
            {
                Matrix4x4 matrixThis = *this;
                MultiplyMatrix(matrixThis, matrixA);
            }
            // the upper three rows, in float
            operator Matrix3x4<float>()
            {
                Matrix3x4<float> narrowed(Matrix3x4<float>::NoInit);
                narrowed.M[0][0] = (float)this->M[0][0];
                narrowed.M[0][1] = (float)this->M[0][1];
                narrowed.M[0][2] = (float)this->M[0][2];
                narrowed.M[0][3] = (float)this->M[0][3];
                narrowed.M[1][0] = (float)this->M[1][0];
                narrowed.M[1][1] = (float)this->M[1][1];
                narrowed.M[1][2] = (float)this->M[1][2];
                narrowed.M[1][3] = (float)this->M[1][3];
                narrowed.M[2][0] = (float)this->M[2][0];
                narrowed.M[2][1] = (float)this->M[2][1];
                narrowed.M[2][2] = (float)this->M[2][2];
                narrowed.M[2][3] = (float)this->M[2][3];
                return narrowed;

            }
        };
    }

    template <class Element>
    class Ptr;

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0 to 5 and their names)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const = 0;
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
            virtual void SetMatrix(const Render::Matrix2x4<float>&);
            virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
            virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
        };

        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class): only its size is known here
                    class Object
                    {
                    private:
                        uint8_t unknown000[0x40];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members, appendTranslation and its parameters)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void appendTranslation(const Value& result, double x, double y, double z);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D.appendTranslation(): the translation is appended (a point is transformed
                    // by the matrix first, then moved). A matrix that belongs to a display object works in twips, so
                    // the offsets are converted, and the display object takes the new matrix on.
                    void Matrix3D::appendTranslation(const Value& result, double x, double y, double z)
                    {
                        if (pDispObj)
                        {
                            mat4.Append(Render::Matrix4x4<double>::Translation(
                                Render::PixelsToTwips(x), Render::PixelsToTwips(y), Render::PixelsToTwips(z)));
                            Render::Matrix3x4<float> m(mat4);
                            pDispObj->SetMatrix3D(m);
                        }
                        else
                        {
                            mat4.Append(Render::Matrix4x4<double>::Translation(x, y, z));
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_appendTranslation

// @f4 0x1423cdf60  Scaleform/gfx/as3/obj/geom/as3_obj_geom_transform.cpp:99
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint64_t security_cookie;
extern void Scaleform_Render_Cxform_ctor(uint64_t);
extern void Scaleform_Render_Cxform_Normalize(uint64_t);
extern void Scaleform_GFx_DisplayObjectBase_SetCxform(uint64_t, uint64_t);

void Scaleform_GFx_AS3_Instances_fl_geom_Transform_colorTransformSet(int64_t self,uint64_t result,int64_t value)
{
  uint8_t buffer58 [32];
  float frame38[8];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer58;
  if (*(int64_t *)(self + 0x40) != 0) {
    Scaleform_Render_Cxform_ctor((uint64_t)(frame38));
    if (value != 0) {
      frame38[0] = (float)*(double *)(value + 0x70);
      frame38[1] = (float)*(double *)(value + 0x60);
      frame38[2] = (float)*(double *)(value + 0x50);
      frame38[3] = (float)*(double *)(value + 0x40);
      frame38[4] = (float)*(double *)(value + 0x78);
      frame38[5] = (float)*(double *)(value + 0x68);
      frame38[6] = (float)*(double *)(value + 0x58);
      frame38[7] = (float)*(double *)(value + 0x48);
      Scaleform_Render_Cxform_Normalize((uint64_t)(frame38));
    }
    Scaleform_GFx_DisplayObjectBase_SetCxform((uint64_t)(*(uint64_t *)(self + 0x40)), (uint64_t)(frame38));
    ((Callback2V)(*(uint64_t *)(**(int64_t **)(self + 0x40) + 0x1a8)))((uint64_t)(*(int64_t **)(self + 0x40)), (uint64_t)(0));
  }
  return;
}

// @f4 0x1423cf880  Scaleform/gfx/as3/obj/geom/as3_obj_geom_perspectiveprojection.cpp:125
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_fieldOfViewSet {
extern double tan_2(double);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    unsigned char rest[24];
};

namespace Instances {
namespace fl_geom {

struct VmObject
{
    unsigned char pad[0x2d0];
    void* root;
};

struct RootObject
{
    unsigned char pad[0x10];
    void* movie;
};

struct MovieVtable
{
    void* slots[18];
    float* (__fastcall* getRect)(void* self, float* rect);
};

struct Movie
{
    MovieVtable* vtable;
};

struct DisplayVtable
{
    void* slots[39];
    void (__fastcall* setFov)(void* self, double fov);
    void* unused;
    void (__fastcall* setFocalLength)(void* self, double length);
};

struct DisplayObject
{
    DisplayVtable* vtable;
};

class PerspectiveProjection
{
public:
    void fieldOfViewSet(const Value& result, double value); // src: PC_PDB_2019 0x1423cf880
private:
    unsigned char base[0x28];
    void* pTraits;
    unsigned char base2[0x18];
    double focalLength;
    double fieldOfView;
    DisplayObject* pDispObj;
};

void PerspectiveProjection::fieldOfViewSet(const Value& result, double value)
{
    (void)result;

    void* object = pTraits;
    fieldOfView = static_cast<float>(value);

    void** vmSlots = static_cast<void**>(object);
    VmObject* vm = static_cast<VmObject*>(vmSlots[0x80 / 8]);
    RootObject* root = static_cast<RootObject*>(vm->root);
    Movie* movie = static_cast<Movie*>(root->movie);

    float rect[4];
    float* bounds = movie->vtable->getRect(movie, rect);

    double halfWidth = static_cast<double>((bounds[2] - bounds[0]) * 0.5f);
    double angle = fieldOfView * 0.5 * 3.141592653589793 / 180.0;
    focalLength = halfWidth / tan_2(angle);

    DisplayObject* dispObj = pDispObj;
    if (dispObj)
    {
        dispObj->vtable->setFov(dispObj, fieldOfView);
        pDispObj->vtable->setFocalLength(pDispObj, focalLength * 20.0);
    }
}

} // namespace fl_geom
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_fieldOfViewSet

// @f4 0x1423cf970  Scaleform/gfx/as3/obj/geom/as3_obj_geom_perspectiveprojection.cpp:101
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_focalLengthSet {
// src: PC_PDB_2019 0x1423cf970 (Scaleform/GFx/AS3/Obj/Geom/AS3_Obj_Geom_All.cpp)
// PerspectiveProjection::focalLengthSet: stores the focal length, derives the field of view from the visible frame
// width and pushes both to the display object (focal length in twips).

namespace Scaleform {
namespace Render {

// src: Scaleform SDK (Render::Rect<T>)
template <class T>
class Rect
{
public:
    T Width() const { return x2 - x1; }

    T x1, y1, x2, y2;
};

typedef Rect<float> RectF;

} // namespace Render

namespace GFx {

// src: Scaleform SDK (Movie interface, slot 18 GetVisibleFrameRect)
class MovieImpl
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual Render::RectF GetVisibleFrameRect() const;
};

// src: Scaleform SDK (MovieRoot, the movie pointer)
class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }

    void* pVtable;           // 00
    void* pRefCount;         // 08
    MovieImpl* pMovieImpl;   // 10
};

// src: Scaleform SDK (DisplayObject: slots 39 SetFOV, 41 SetFocalLength)
class DisplayObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void SetFOV(double fovAngle);
    virtual void VirtualSlot40();
    virtual void SetFocalLength(double focalLength);
};

namespace AS3 {

class Value;

// src: PC_PDB_2019 (AS3::VM; the AS3 movie root's VM keeps the movie root at 2d0)
class VM
{
public:
    MovieRoot* GetMovieRoot() const { return pMovieRoot; }

    char unk000[0x2d0];
    MovieRoot* pMovieRoot;   // 2d0
};

namespace InstanceTraits {

// src: Scaleform SDK (InstanceTraits::Traits, the VM reference)
class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char unk00[0x80];
    VM* pVM;   // 80
};

} // namespace InstanceTraits

namespace Instances {
namespace fl {

// src: Scaleform SDK (Instances::fl::Object, the traits pointer)
class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    char unk00[0x28];
    InstanceTraits::Traits* pTraits;   // 28
    char unk30[0x40 - 0x30];
};

} // namespace fl

namespace fl_geom {

// src: PC_PDB_2019
class PerspectiveProjection : public fl::Object
{
public:
    void focalLengthSet(const Value& result, double value);

    float projectionCenter[2];     // 40 Render::Point<float>
    double focalLength;            // 48
    double fieldOfView;            // 50
    DisplayObject* pDispObj;       // 58
};

void PerspectiveProjection::focalLengthSet(const Value& result, double value)
{
    focalLength = (float)value;
    fieldOfView = atan(GetVM().GetMovieRoot()->GetMovieImpl()->GetVisibleFrameRect().Width() / (focalLength * 2)) *
                  (360 / 3.1415926535897932);
    if (pDispObj)
    {
        pDispObj->SetFOV(fieldOfView);
        pDispObj->SetFocalLength(focalLength * 20);
    }
}

} // namespace fl_geom
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_focalLengthSet

// @f4 0x1423cfd60  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.cpp:321
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_identity {
// src: PC_PDB_2019 0x1423cfd60 (function name)
// src: PDB 1.10.155 (class, member, method, enumerator, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class Element>
        class Matrix2x4;
        class TreeNode;

        namespace ContextImpl
        {
            class Context;
        }

        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member). The float form's rows start on a 16-byte boundary, as the library declares it for
        // its SIMD builds.
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set)
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Matrix3x4(NoInitType) {}
            Matrix3x4(const Matrix3x4& mat) { *this = mat; }

            const Matrix3x4& operator=(const Matrix3x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, SetIdentity, Clear, the conversion to Matrix3x4<float>)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
                this->M[3][3] = 1;
            }

            // the upper three rows, in float
            operator Matrix3x4<float>()
            {
                Matrix3x4<float> narrowed(Matrix3x4<float>::NoInit);
                narrowed.M[0][0] = (float)this->M[0][0];
                narrowed.M[0][1] = (float)this->M[0][1];
                narrowed.M[0][2] = (float)this->M[0][2];
                narrowed.M[0][3] = (float)this->M[0][3];
                narrowed.M[1][0] = (float)this->M[1][0];
                narrowed.M[1][1] = (float)this->M[1][1];
                narrowed.M[1][2] = (float)this->M[1][2];
                narrowed.M[1][3] = (float)this->M[1][3];
                narrowed.M[2][0] = (float)this->M[2][0];
                narrowed.M[2][1] = (float)this->M[2][1];
                narrowed.M[2][2] = (float)this->M[2][2];
                narrowed.M[2][3] = (float)this->M[2][3];
                return narrowed;

            }
        };
    }

    template <class Element>
    class Ptr;

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0 to 5 and their names)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const = 0;
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
            virtual void SetMatrix(const Render::Matrix2x4<float>&);
            virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
            virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
        };

        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class): only its size is known here
                    class Object
                    {
                    private:
                        uint8_t unknown000[0x40];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members, identity and its parameter)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void identity(const Value& result);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D.identity(): the matrix becomes the identity, and the display object it
                    // belongs to, if any, takes it on.
                    void Matrix3D::identity(const Value& result)
                    {
                        mat4.SetIdentity();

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
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_identity

// @f4 0x1423d0550  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.cpp:349
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_invert {
// src: PC_PDB_2019 0x1423d0550 (function name)
// src: PDB 1.10.155 (class, member, method, enumerator, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class Element>
        class Matrix2x4;
        class TreeNode;

        namespace ContextImpl
        {
            class Context;
        }

        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member). The float form's rows start on a 16-byte boundary, as the library declares it for
        // its SIMD builds.
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set)
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Matrix3x4(NoInitType) {}
            Matrix3x4(const Matrix3x4& mat) { *this = mat; }

            const Matrix3x4& operator=(const Matrix3x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, Invert, the conversion to Matrix3x4<float>)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            void Invert();

            // the upper three rows, in float
            operator Matrix3x4<float>()
            {
                Matrix3x4<float> narrowed(Matrix3x4<float>::NoInit);
                narrowed.M[0][0] = (float)this->M[0][0];
                narrowed.M[0][1] = (float)this->M[0][1];
                narrowed.M[0][2] = (float)this->M[0][2];
                narrowed.M[0][3] = (float)this->M[0][3];
                narrowed.M[1][0] = (float)this->M[1][0];
                narrowed.M[1][1] = (float)this->M[1][1];
                narrowed.M[1][2] = (float)this->M[1][2];
                narrowed.M[1][3] = (float)this->M[1][3];
                narrowed.M[2][0] = (float)this->M[2][0];
                narrowed.M[2][1] = (float)this->M[2][1];
                narrowed.M[2][2] = (float)this->M[2][2];
                narrowed.M[2][3] = (float)this->M[2][3];
                return narrowed;

            }
        };
    }

    template <class Element>
    class Ptr;

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0 to 5 and their names)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const = 0;
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
            virtual void SetMatrix(const Render::Matrix2x4<float>&);
            virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
            virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
        };

        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class): only its size is known here
                    class Object
                    {
                    private:
                        uint8_t unknown000[0x40];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members, invert and its parameter)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void invert(bool& result);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D.invert(): the matrix is inverted in place, and the display object it
                    // belongs to, if any, takes it on; the result is always true.
                    void Matrix3D::invert(bool& result)
                    {
                        mat4.Invert();

                        if (pDispObj)
                        {
                            Render::Matrix3x4<float> m(mat4);
                            pDispObj->SetMatrix3D(m);
                        }

                        result = true;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_invert

// @f4 0x1423d0be0  Scaleform/gfx/as3/obj/geom/as3_obj_geom_transform.cpp:251
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_matrix3DSet {
// src: PC_PDB_2019 0x1423d0be0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, layouts, virtual slots, base classes, template
// arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (class)
    template <int Id>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (member, the member access, the conversion to a pointer)
    template <class Element>
    class Ptr
    {
    public:
        Element* operator->() const { return pObject; }
        operator Element*() const { return pObject; }

    private:
        Element* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (function name and parameter): a pixel is 20 twips
        template <class Amount>
        Amount PixelsToTwips(Amount x)
        {
            return Amount(x * Amount(20.));
        }

        template <class Element>
        class Matrix2x4Data;

        // src: PDB 1.10.155 (member). The float form starts on a 16-byte boundary, as the library declares it for its
        // SIMD builds.
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity): a 2D transform, two rows
        template <class Element>
        class Matrix2x4 : public Matrix2x4Data<Element>
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                this->M[0][0] = 1;
                this->M[0][1] = 0;
                this->M[0][2] = 0;
                this->M[0][3] = 0;
                this->M[1][0] = 0;
                this->M[1][1] = 1;
                this->M[1][2] = 0;
                this->M[1][3] = 0;
            }
        };

        // src: PDB 1.10.155 (member); the float form is aligned as the library declares it
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        template <>
        class Matrix4x4Data<float>
        {
        public:
            __declspec(align(16)) float M[4][4];
        };

        // src: PDB 1.10.155 (base, constructors, assignment, Set overloads, SetIdentity, Clear, Data, the element
        // access): a 3D transform, four rows
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Matrix4x4() { SetIdentity(); }
            Matrix4x4(const Matrix4x4& other) { *this = other; }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
                this->M[3][3] = 1;
            }

            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            Element* Data() { return &this->M[0][0]; }
            const Element* Data() const { return &this->M[0][0]; }
            Element operator[](int pos) const { return Data()[pos]; }

            const Matrix4x4& operator=(const Matrix4x4& other)
            {
                Set(other);
                return *this;
            }

            void Set(const Element* values, int count) { memcpy(this->M, values, count * sizeof(Element)); }
            void Set(const Matrix4x4& other) { Set(&other.M[0][0], 16); }
        };

        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member), aligned as the library declares it
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, the constructor from a Matrix4x4, Tx / Ty / Tz, GetRotation, GetEulerAngles, the
        // scales): a 3D transform, three rows; the translation is the last column
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            // the first three rows
            Matrix3x4(const Matrix4x4<Element>& source)
            {
                this->M[0][0] = source.M[0][0];
                this->M[0][1] = source.M[0][1];
                this->M[0][2] = source.M[0][2];
                this->M[0][3] = source.M[0][3];
                this->M[1][0] = source.M[1][0];
                this->M[1][1] = source.M[1][1];
                this->M[1][2] = source.M[1][2];
                this->M[1][3] = source.M[1][3];
                this->M[2][0] = source.M[2][0];
                this->M[2][1] = source.M[2][1];
                this->M[2][2] = source.M[2][2];
                this->M[2][3] = source.M[2][3];
            }

            Element& Tx() { return this->M[0][3]; }
            Element& Ty() { return this->M[1][3]; }
            Element& Tz() { return this->M[2][3]; }

            // the rotation about each axis, in radians
            void GetRotation(Element* eX, Element* eY, Element* eZ) const { GetEulerAngles(eX, eY, eZ); }

            // the length of each column
            Element GetXScale() const
            {
                return sqrtf(this->M[0][0] * this->M[0][0] + this->M[1][0] * this->M[1][0] +
                             this->M[2][0] * this->M[2][0]);
            }

            Element GetYScale() const
            {
                return sqrtf(this->M[0][1] * this->M[0][1] + this->M[1][1] * this->M[1][1] +
                             this->M[2][1] * this->M[2][1]);
            }

            Element GetZScale() const
            {
                return sqrtf(this->M[0][2] * this->M[0][2] + this->M[1][2] * this->M[1][2] +
                             this->M[2][2] * this->M[2][2]);
            }

        private:
            void GetEulerAngles(Element* eX, Element* eY, Element* eZ) const;
        };

        // src: PDB 1.10.155 (enumeration, the enumerator used here)
        enum TreeNodeFlags
        {
            NF_3D = 0x200
        };

        namespace ContextImpl
        {
            struct SnapshotPage;

            // src: PDB 1.10.155 (slot 0, member): the data of a render tree entry
            class EntryData
            {
            public:
                virtual ~EntryData();

                uint8_t unknown008[0x2];
                unsigned short Flags;
            };

            // src: PDB 1.10.155 (size, GetReadOnlyDataBase): an entry of the render tree; entries live in pages
            // aligned on 4 KB
            class Entry
            {
            public:
                const EntryData* GetReadOnlyDataBase() const;

            private:
                uint8_t unknown000[0x38];
            };

            // src: PDB 1.10.155 (member)
            struct EntryPageBase
            {
                uint8_t unknown000[0x20];
                SnapshotPage* pSnapshotPage;
                uint8_t unknown028[0x10];
            };

            // src: PDB 1.10.155 (base, member)
            struct EntryPage : public EntryPageBase
            {
                Entry Entries[72];
            };

            // src: PDB 1.10.155 (member)
            struct SnapshotPage
            {
                uint8_t unknown000[0x28];
                EntryData* pData[72];
            };

            // src: PDB 1.10.155 (members, constructor, GetData): an entry's page and its index in it
            class EntryRef
            {
            public:
                EntryRef(const Entry* entry)
                {
                    pPage = (EntryPage*)((unsigned __int64)entry & ~(unsigned __int64)(0x1000 - 1));
                    Index = unsigned(entry - &pPage->Entries[0]);
                }

                // the entry's data in the page's current snapshot
                EntryData* GetData() const { return pPage->pSnapshotPage->pData[Index]; }

            private:
                EntryPage* pPage;
                unsigned int Index;
            };

            inline const EntryData* Entry::GetReadOnlyDataBase() const { return EntryRef(this).GetData(); }
        }

        // src: PDB 1.10.155 (base, NodeData with its base and Is3D, GetReadOnlyData, Is3D): a node of the render tree
        class TreeNode : public ContextImpl::Entry
        {
        public:
            class NodeData : public ContextImpl::EntryData
            {
            public:
                bool Is3D() const { return (Flags & NF_3D) != 0; }
            };

            const NodeData* GetReadOnlyData() const { return static_cast<const NodeData*>(GetReadOnlyDataBase()); }
            bool Is3D() const { return GetReadOnlyData()->Is3D(); }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0, 5 and 53 with their names, GeomDataType with its members and
        // constructor, GetGeomData, SetGeomData, Is3D, Clear3D and their parameters, the member pRenNode); the slots
        // this function does not call are named by their vtable offsets (slot 1 as unknownVirtual008, its offset name
        // being a field's)
        class DisplayObjectBase
        {
        public:
            // the display object's position (in twips), scales (in percent) and rotations (in degrees)
            struct GeomDataType : public NewOverrideBase<322>
            {
                GeomDataType()
                {
                    X = Y = 0;
                    Rotation = 0;
                    XScale = YScale = 100;
                    Z = XRotation = YRotation = 0;
                    ZScale = 100;
                }

                int X;
                int Y;
                double XScale;
                double YScale;
                double Rotation;
                Render::Matrix2x4<float> OrigMatrix;
                double Z;
                double ZScale;
                double XRotation;
                double YRotation;
            };

            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void SetMatrix3D(const Render::Matrix3x4<float>& m);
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
            virtual void SetAcceptAnimMoves(bool accept);

            GeomDataType& GetGeomData(GeomDataType& geomData) const;
            void SetGeomData(const GeomDataType& gd);
            bool Is3D() const { return (pRenNode && pRenNode->Is3D()); }
            void Clear3D(bool bInherit);

        private:
            uint8_t unknown008[0x40];
            Ptr<Render::TreeNode> pRenNode;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            class Value;
            class Traits;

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

            // src: PDB 1.10.155 (member)
            template <class T>
            class SPtr
            {
            private:
                T* pObject;
            };

            // src: PDB 1.10.155 (base, member)
            class Object : public GASRefCountBase
            {
            private:
                SPtr<Traits> pTraits;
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
                    // src: PDB 1.10.155 (base, members, GetMatrix3DF)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        Render::Matrix4x4<float> GetMatrix3DF() const;

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // Matrix3D::GetMatrix3DF is defined here, written inline only so the checker accepts a second
                    // definition; the original unit defined it beside this function, and the compiler keeps it out of
                    // line as in the game. The matrix as floats.
                    inline Render::Matrix4x4<float> Matrix3D::GetMatrix3DF() const
                    {
                        Render::Matrix4x4<float> converted;
                        for (int index = 0; index < 16; index++)
                        {
                            converted.Data()[index] = (float)mat4[index];
                        }
                        return converted;
                    }

                    // src: PDB 1.10.155 (base, member, matrix3DSet)
                    class Transform : public fl::Object
                    {
                    public:
                        void matrix3DSet(const Value& result, Matrix3D* value);

                    private:
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Transform.matrix3D setter. With a matrix, the display object takes it (its
                    // translation turned into twips) as its 3D matrix, and its position, rotations (in degrees) and
                    // scales (in percent) are updated to match. Without one, any 3D is cleared. Either way the
                    // object stops following its timeline's moves.
                    void Transform::matrix3DSet(const Value& result, Matrix3D* value)
                    {
                        if (pDispObj)
                        {
                            if (value)
                            {
                                Render::Matrix4x4<float> mat4 = value->GetMatrix3DF();
                                Render::Matrix3x4<float> mat(mat4);

                                mat.Tx() = Render::PixelsToTwips(mat.Tx());
                                mat.Ty() = Render::PixelsToTwips(mat.Ty());
                                mat.Tz() = Render::PixelsToTwips(mat.Tz());
                                pDispObj->SetMatrix3D(mat);

                                DisplayObjectBase::GeomDataType geomData;
                                pDispObj->GetGeomData(geomData);
                                geomData.X = (int)mat.Tx();
                                geomData.Y = (int)mat.Ty();
                                geomData.Z = (int)mat.Tz();

                                float ex, ey, ez;
                                mat.GetRotation(&ex, &ey, &ez);

                                geomData.Rotation = double(ez) * 180.0 / 3.14159265358979323846;
                                geomData.XRotation = double(ex) * 180.0 / 3.14159265358979323846;
                                geomData.YRotation = double(ey) * 180.0 / 3.14159265358979323846;
                                geomData.XScale = mat.GetXScale() * 100;
                                geomData.YScale = mat.GetYScale() * 100;
                                geomData.ZScale = mat.GetZScale() * 100;
                                pDispObj->SetGeomData(geomData);
                            }
                            else if (pDispObj->Is3D())
                            {
                                pDispObj->Clear3D(false);
                            }
                            pDispObj->SetAcceptAnimMoves(false);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_matrix3DSet

// @f4 0x1423d1230  Scaleform/gfx/as3/obj/geom/as3_obj_geom_transform.cpp:196
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_matrixSet {
// src: PC_PDB_2019 0x1423d1230 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, layouts, virtual slots, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (PixelsToTwips<float>): twenty twips to a pixel
        template <class Number>
        Number PixelsToTwips(Number pixels)
        {
            return Number(pixels * Number(20.));
        }

        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetIdentity, SetMatrix, Tx, Ty, the scale and rotation getters)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4() { SetIdentity(); }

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

            // the rows (scale x, shear x, translation x) and (shear y, scale y, translation y)
            void SetMatrix(float scaleX, float shearX, float moveX, float shearY, float scaleY, float moveY)
            {
                M[0][0] = scaleX;
                M[0][1] = shearX;
                M[0][2] = 0;
                M[0][3] = moveX;
                M[1][0] = shearY;
                M[1][1] = scaleY;
                M[1][2] = 0;
                M[1][3] = moveY;
            }

            const float& Tx() const { return M[0][3]; }
            const float& Ty() const { return M[1][3]; }

            double GetXScaleDouble() const
            {
                return sqrt(double(M[0][0]) * double(M[0][0]) + double(M[1][0]) * double(M[1][0]));
            }
            double GetYScaleDouble() const
            {
                return sqrt(double(M[1][1]) * double(M[1][1]) + double(M[0][1]) * double(M[0][1]));
            }
            double GetRotationDouble() const { return atan2(double(M[1][0]), double(M[0][0])); }
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 3 and 53, the Matrix type, GeomDataType with its members and constructor,
        // GetGeomData, SetGeomData); the slots this function does not call are named by their vtable offsets
        class DisplayObjectBase
        {
        public:
            typedef Render::Matrix2x4<float> Matrix;

            struct GeomDataType
            {
                GeomDataType()
                {
                    X = Y = 0;
                    Rotation = 0;
                    XScale = YScale = 100;
                    Z = XRotation = YRotation = 0;
                    ZScale = 100;
                }

                int X;
                int Y;
                double XScale;
                double YScale;
                double Rotation;
                Matrix OrigMatrix;
                double Z;
                double ZScale;
                double XRotation;
                double YRotation;
            };

            virtual void unknownVirtual000();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void SetMatrix(const Matrix& matrix);
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual void unknownVirtual0a8();
            virtual void unknownVirtual0b0();
            virtual void unknownVirtual0b8();
            virtual void unknownVirtual0c0();
            virtual void unknownVirtual0c8();
            virtual void unknownVirtual0d0();
            virtual void unknownVirtual0d8();
            virtual void unknownVirtual0e0();
            virtual void unknownVirtual0e8();
            virtual void unknownVirtual0f0();
            virtual void unknownVirtual0f8();
            virtual void unknownVirtual100();
            virtual void unknownVirtual108();
            virtual void unknownVirtual110();
            virtual void unknownVirtual118();
            virtual void unknownVirtual120();
            virtual void unknownVirtual128();
            virtual void unknownVirtual130();
            virtual void unknownVirtual138();
            virtual void unknownVirtual140();
            virtual void unknownVirtual148();
            virtual void unknownVirtual150();
            virtual void unknownVirtual158();
            virtual void unknownVirtual160();
            virtual void unknownVirtual168();
            virtual void unknownVirtual170();
            virtual void unknownVirtual178();
            virtual void unknownVirtual180();
            virtual void unknownVirtual188();
            virtual void unknownVirtual190();
            virtual void unknownVirtual198();
            virtual void unknownVirtual1a0();
            virtual void SetAcceptAnimMoves(bool accept);

            GeomDataType& GetGeomData(GeomDataType& geomData) const;
            void SetGeomData(const GeomDataType& geomData);
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class; size)
                    class Object
                    {
                    private:
                        uint8_t unknown000[0x40];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (base, members)
                    class Matrix : public fl::Object
                    {
                    public:
                        double a;
                        double b;
                        double c;
                        double d;
                        double tx;
                        double ty;
                    };

                    // src: PDB 1.10.155 (base, member, matrixSet and its parameters)
                    class Transform : public fl::Object
                    {
                    public:
                        void matrixSet(const Value& result, Matrix* value);

                    private:
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Transform.matrix setter: the display object takes the matrix (its translation
                    // converted to twips), and its position, rotation and scales are brought in line with it. The
                    // object stops taking the timeline's moves either way.
                    void Transform::matrixSet(const Value& result, Matrix* value)
                    {
                        if (pDispObj)
                        {
                            if (value)
                            {
                                DisplayObjectBase::Matrix mat;
                                float scaleX = (float)value->a;
                                float shearY = (float)value->b;
                                float shearX = (float)value->c;
                                float scaleY = (float)value->d;
                                float moveX = Render::PixelsToTwips((float)value->tx);
                                float moveY = Render::PixelsToTwips((float)value->ty);

                                mat.SetMatrix(scaleX, shearX, moveX, shearY, scaleY, moveY);
                                pDispObj->SetMatrix(mat);

                                DisplayObjectBase::GeomDataType geomData;
                                pDispObj->GetGeomData(geomData);
                                geomData.X = (int)mat.Tx();
                                geomData.Y = (int)mat.Ty();
                                geomData.Rotation = mat.GetRotationDouble() * 180 / 3.14159265358979323846;
                                geomData.XScale = mat.GetXScaleDouble() * 100;
                                geomData.YScale = mat.GetYScaleDouble() * 100;
                                pDispObj->SetGeomData(geomData);
                            }
                            pDispObj->SetAcceptAnimMoves(false);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_matrixSet

// @f4 0x1423d1ba0  Scaleform/gfx/as3/obj/geom/as3_obj_geom_transform.cpp:321
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_perspectiveProjectionSet {
// src: PC_PDB_2019 0x1423d1ba0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the constructors, SetPoint, the assignment)
        template <class T>
        class Point
        {
        public:
            Point(T x2, T y2) { SetPoint(x2, y2); }
            Point(const Point& pt) { SetPoint(pt); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }
            void SetPoint(const Point& pt) { SetPoint(pt.x, pt.y); }

            const Point& operator=(const Point& pt)
            {
                SetPoint(pt);
                return *this;
            }

            T x;
            T y;
        };

        typedef Point<float> PointF;

        // src: PDB 1.10.155 (class template, members x, y and z, the constructor from three values, SetPoint)
        template <class T>
        class Point3
        {
        public:
            Point3(T x2, T y2, T z2) { SetPoint(x2, y2, z2); }

            void SetPoint(T x2, T y2, T z2)
            {
                x = x2;
                y = y2;
                z = z2;
            }

            T x;
            T y;
            T z;
        };

        typedef Point3<float> Point3F;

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

        // the library's pixel to twips conversion (twenty twips to the pixel), for a number and for a point
        template <typename T>
        T PixelsToTwips(T x)
        {
            return T(x * T(20.));
        }

        inline PointF PixelsToTwips(const PointF& pt)
        {
            return PointF(PixelsToTwips(pt.x), PixelsToTwips(pt.y));
        }
    }

    using Render::PixelsToTwips;

    namespace GFx
    {
        class InteractiveObject;

        // src: PDB 1.10.155 (class, the parent pointer, GetParent, Local3DToGlobal, LocalToGlobal, the virtual slots up to
        // SetProjectionCenter); the members and slots in between are gaps and offset names
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void ClearProjectionMatrix3D();
            virtual void unknown048();
            virtual void unknown050();
            virtual void ClearViewMatrix3D();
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
            virtual void SetFOV(double);
            virtual void unknown140();
            virtual void SetFocalLength(double);
            virtual void unknown150();
            virtual void SetProjectionCenter(Render::PointF);

            InteractiveObject* GetParent() const { return pParent; }

            Render::PointF Local3DToGlobal(const Render::Point3F& ptIn) const;

            Render::PointF LocalToGlobal(const Render::PointF& ptIn) const
            {
                return Local3DToGlobal(Render::Point3F(ptIn.x, ptIn.y, 0));
            }

        private:
            unsigned char unknown008d[0x30];
            InteractiveObject* pParent;
            unsigned char unknown040[0x30];
        };

        // src: PDB 1.10.155 (classes, bases)
        class DisplayObject : public DisplayObjectBase
        {
        private:
            unsigned char unknown070[0x20];
        };

        class InteractiveObject : public DisplayObject
        {
        private:
            unsigned char unknown090[0x48];
        };

        // src: PDB 1.10.155 (class, base, the virtual slots up to GetVisibleFrameRect)
        class Movie
        {
        public:
            virtual ~Movie();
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

        // src: PDB 1.10.155 (class, base)
        class MovieImpl : public Movie
        {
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
            class Value;
            class Object;
            class Class;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class, base)
            class MovieRoot : public ASMovieRootBase
            {
            };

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

            // src: PDB 1.10.155 (class); the members are a gap
            class VM
            {
            private:
                unsigned char unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (class, base, member pMovieRoot, GetMovieImpl)
            class ASVM : public VM
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }

                MovieRoot* pMovieRoot;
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
                    // src: PDB 1.10.155 (class, base, members projectionCenter, focalLength, fieldOfView and pDispObj, CalculateFocalLength,
                    // GetProjectionCenter, GetFOV, GetFocalLength, SetFocalLength)
                    class PerspectiveProjection : public fl::Object
                    {
                    public:
                        double CalculateFocalLength(float stageWidth);

                        Render::PointF& GetProjectionCenter() { return projectionCenter; }
                        double GetFOV() const { return fieldOfView; }
                        double GetFocalLength() const { return focalLength; }
                        void SetFocalLength(double f) { focalLength = f; }

                        Render::PointF projectionCenter;
                        double focalLength;
                        double fieldOfView;
                        DisplayObject* pDispObj;
                    };

                    // src: PDB 1.10.155 (class, base, member pDispObj, perspectiveProjectionSet)
                    class Transform : public fl::Object
                    {
                    public:
                        void perspectiveProjectionSet(const Value& result, PerspectiveProjection* value);

                        DisplayObject* pDispObj;
                    };

                    // written after the Scaleform GFx 4.3 source's structure (own words): the focal length that gives the stage width the
                    // given field of view; the library's degrees-to-radians expansion is written out
                    double PerspectiveProjection::CalculateFocalLength(float stageWidth)
                    {
                        return (stageWidth / 2.f) / tan(fieldOfView / 2.f * 3.14159265358979323846 / 180.0);
                    }

                    // written after the Scaleform GFx 4.3 source's structure: with a projection and a display object, the focal length is
                    // recomputed from the visible stage width and the display object takes the focal length, the field of view and the
                    // projection center (in twips, moved to global space when it has a parent); otherwise its projection is reset
                    void Transform::perspectiveProjectionSet(const Value& result, PerspectiveProjection* value)
                    {
                        if (value && pDispObj)
                        {
                            ASVM& machine = static_cast<ASVM&>(GetVM());

                            float visibleWidth = machine.GetMovieImpl()->GetVisibleFrameRect().Width();
                            value->SetFocalLength(value->CalculateFocalLength(visibleWidth));

                            value->pDispObj = pDispObj;

                            pDispObj->SetFocalLength((float)PixelsToTwips(value->GetFocalLength()));
                            pDispObj->SetFOV((float)value->GetFOV());

                            Render::PointF centerInTwips = PixelsToTwips(value->GetProjectionCenter());
                            Render::PointF globalCenter = (pDispObj->GetParent()) ? pDispObj->GetParent()->LocalToGlobal(centerInTwips) : centerInTwips;
                            pDispObj->SetProjectionCenter(globalCenter);
                        }
                        else
                        {
                            pDispObj->SetFocalLength(0.0);
                            pDispObj->SetFOV(0.0);
                            pDispObj->ClearProjectionMatrix3D();
                            pDispObj->ClearViewMatrix3D();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_perspectiveProjectionSet

// @f4 0x1423d2710  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.cpp:138
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_positionSet {
// src: PC_PDB_2019 0x1423d2710 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, helper names, layouts, base classes, template arguments, virtual slots, enum values)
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

        // twenty twips to the pixel
        inline double PixelsToTwips(double pixels) { return pixels * 20.0; }

        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix4x4Data
        {
        public:
            T M[4][4];
        };

        // src: PDB 1.10.155 (base, Tx, Ty, Tz, conversion to the float 3x4 form)
        template <class T>
        class Matrix4x4 : public Matrix4x4Data<T>
        {
        public:
            T& Tx() { return this->M[0][3]; }
            T& Ty() { return this->M[1][3]; }
            T& Tz() { return this->M[2][3]; }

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
            // src: PDB 1.10.155 (layout)
            class Object
            {
            public:
                uint8_t unknown000[0x40];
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
                    // src: PDB 1.10.155 (base, members, xGet, yGet, zGet)
                    class Vector3D : public fl::Object
                    {
                    public:
                        void xGet(double& result) { result = x; }
                        void yGet(double& result) { result = y; }
                        void zGet(double& result) { result = z; }

                        double x;
                        double y;
                        double z;
                        double w;
                    };

                    // src: PDB 1.10.155 (base, members, positionSet)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void positionSet(const Value& result, Vector3D* value);

                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    void Matrix3D::positionSet(const Value& result, Vector3D* value)
                    {
                        // the translation column takes the point in twips
                        double coord;
                        value->xGet(coord);
                        mat4.Tx() = Render::PixelsToTwips(coord);
                        value->yGet(coord);
                        mat4.Ty() = Render::PixelsToTwips(coord);
                        value->zGet(coord);
                        mat4.Tz() = Render::PixelsToTwips(coord);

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
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_positionSet

// @f4 0x1423d2a90  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.cpp:401
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_prependRotation {
// src: PC_PDB_2019 0x1423d2a90 (function name)
// src: PDB 1.10.155 (class, member, method, enumerator, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class Element>
        class Matrix2x4;
        class TreeNode;

        namespace ContextImpl
        {
            class Context;
        }

        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member). The float form's rows start on a 16-byte boundary, as the library declares it for
        // its SIMD builds.
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set)
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Matrix3x4(NoInitType) {}
            Matrix3x4(const Matrix3x4& mat) { *this = mat; }

            const Matrix3x4& operator=(const Matrix3x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
        };

        // src: PDB 1.10.155 (members, constructors, SetPoint, assignment and their parameters)
        template <class Element>
        class Point3
        {
        public:
            Point3() {}
            Point3(Element x2, Element y2, Element z2) { SetPoint(x2, y2, z2); }
            Point3(const Point3& pt) { SetPoint(pt); }

            void SetPoint(Element x2, Element y2, Element z2)
            {
                x = x2;
                y = y2;
                z = z2;
            }

            void SetPoint(const Point3& pt) { SetPoint(pt.x, pt.y, pt.z); }

            const Point3& operator=(const Point3& pt)
            {
                SetPoint(pt);
                return *this;
            }

            Element x;
            Element y;
            Element z;
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear, Translation,
        // MultiplyMatrix, MultiplyMatrix_NonOpt and its parameters, Rotation and its parameters, Append and Prepend
        // with their parameter and local, the conversion to Matrix3x4<float>)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Matrix4x4() { SetIdentity(); }
            Matrix4x4(const Matrix4x4& mat) { *this = mat; }
            Matrix4x4(const Matrix4x4& m1, const Matrix4x4& m2) { MultiplyMatrix(m1, m2); }

            const Matrix4x4& operator=(const Matrix4x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix4x4& mat) { Set(&mat.M[0][0], 16); }
            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
                this->M[3][3] = 1;
            }

            // MultiplyMatrix_NonOpt and both Rotations are defined here in the class; the game's code calls their
            // out-of-line copies (src: PC_PDB_2019 0x1423cb0b0, 0x1423cb890, 0x1423cb730).
            void MultiplyMatrix(const Matrix4x4& m1, const Matrix4x4& m2) { MultiplyMatrix_NonOpt(m1, m2); }

            // this = m1 * m2
            void MultiplyMatrix_NonOpt(const Matrix4x4& m1, const Matrix4x4& m2)
            {
                this->M[0][0] = m1.M[0][0] * m2.M[0][0] + m1.M[0][1] * m2.M[1][0] + m1.M[0][2] * m2.M[2][0] + m1.M[0][3] * m2.M[3][0];
                this->M[0][1] = m1.M[0][0] * m2.M[0][1] + m1.M[0][1] * m2.M[1][1] + m1.M[0][2] * m2.M[2][1] + m1.M[0][3] * m2.M[3][1];
                this->M[0][2] = m1.M[0][0] * m2.M[0][2] + m1.M[0][1] * m2.M[1][2] + m1.M[0][2] * m2.M[2][2] + m1.M[0][3] * m2.M[3][2];
                this->M[0][3] = m1.M[0][0] * m2.M[0][3] + m1.M[0][1] * m2.M[1][3] + m1.M[0][2] * m2.M[2][3] + m1.M[0][3] * m2.M[3][3];

                this->M[1][0] = m1.M[1][0] * m2.M[0][0] + m1.M[1][1] * m2.M[1][0] + m1.M[1][2] * m2.M[2][0] + m1.M[1][3] * m2.M[3][0];
                this->M[1][1] = m1.M[1][0] * m2.M[0][1] + m1.M[1][1] * m2.M[1][1] + m1.M[1][2] * m2.M[2][1] + m1.M[1][3] * m2.M[3][1];
                this->M[1][2] = m1.M[1][0] * m2.M[0][2] + m1.M[1][1] * m2.M[1][2] + m1.M[1][2] * m2.M[2][2] + m1.M[1][3] * m2.M[3][2];
                this->M[1][3] = m1.M[1][0] * m2.M[0][3] + m1.M[1][1] * m2.M[1][3] + m1.M[1][2] * m2.M[2][3] + m1.M[1][3] * m2.M[3][3];

                this->M[2][0] = m1.M[2][0] * m2.M[0][0] + m1.M[2][1] * m2.M[1][0] + m1.M[2][2] * m2.M[2][0] + m1.M[2][3] * m2.M[3][0];
                this->M[2][1] = m1.M[2][0] * m2.M[0][1] + m1.M[2][1] * m2.M[1][1] + m1.M[2][2] * m2.M[2][1] + m1.M[2][3] * m2.M[3][1];
                this->M[2][2] = m1.M[2][0] * m2.M[0][2] + m1.M[2][1] * m2.M[1][2] + m1.M[2][2] * m2.M[2][2] + m1.M[2][3] * m2.M[3][2];
                this->M[2][3] = m1.M[2][0] * m2.M[0][3] + m1.M[2][1] * m2.M[1][3] + m1.M[2][2] * m2.M[2][3] + m1.M[2][3] * m2.M[3][3];

                this->M[3][0] = m1.M[3][0] * m2.M[0][0] + m1.M[3][1] * m2.M[1][0] + m1.M[3][2] * m2.M[2][0] + m1.M[3][3] * m2.M[3][0];
                this->M[3][1] = m1.M[3][0] * m2.M[0][1] + m1.M[3][1] * m2.M[1][1] + m1.M[3][2] * m2.M[2][1] + m1.M[3][3] * m2.M[3][1];
                this->M[3][2] = m1.M[3][0] * m2.M[0][2] + m1.M[3][1] * m2.M[1][2] + m1.M[3][2] * m2.M[2][2] + m1.M[3][3] * m2.M[3][2];
                this->M[3][3] = m1.M[3][0] * m2.M[0][3] + m1.M[3][1] * m2.M[1][3] + m1.M[3][2] * m2.M[2][3] + m1.M[3][3] * m2.M[3][3];

            }

            static Matrix4x4 Translation(Element tX, Element tY, Element tZ)
            {
                Matrix4x4 shifted;
                shifted.M[0][3] = tX;
                shifted.M[1][3] = tY;
                shifted.M[2][3] = tZ;
                return shifted;
            }

            static Matrix4x4 Rotation(Element angle, const Point3<Element>& axis)
            {
                Matrix4x4 turned;
                Element cosine = cosf((float)angle);
                Element sine = sinf((float)angle);
                Element versine = 1.0f - cosine;
                Element squareX = axis.x * axis.x;
                Element squareY = axis.y * axis.y;
                Element squareZ = axis.z * axis.z;
                Element versineXY = axis.x * axis.y * versine;
                Element versineXZ = axis.x * axis.z * versine;
                Element versineYZ = axis.y * axis.z * versine;
                Element sineX = axis.x * sine;
                Element sineY = axis.y * sine;
                Element sineZ = axis.z * sine;
                turned.M[0][0] = squareX * versine + cosine;
                turned.M[0][1] = versineXY - sineZ;
                turned.M[0][2] = versineXZ + sineY;
                turned.M[1][0] = versineXY + sineZ;
                turned.M[1][1] = squareY * versine + cosine;
                turned.M[1][2] = versineYZ - sineX;
                turned.M[2][0] = versineXZ - sineY;
                turned.M[2][1] = versineYZ + sineX;
                turned.M[2][2] = squareZ * versine + cosine;
                return turned;
            }

            // The rotation by angle about axis through pivot: move pivot to the origin, rotate, move it back.
            static Matrix4x4 Rotation(Element angle, const Point3<Element>& axis, const Point3<Element>& pivot)
            {
                return Matrix4x4(Translation(-pivot.x, -pivot.y, -pivot.z),
                                 Matrix4x4(Rotation(angle, axis), Translation(pivot.x, pivot.y, pivot.z)));
            }

            // this = matrixA * this
            void Append(const Matrix4x4& matrixA)
            {
                Matrix4x4 matrixThis = *this;
                MultiplyMatrix(matrixA, matrixThis);
            }

            // this = this * matrixA
            void Prepend(const Matrix4x4& matrixA)
            {
                Matrix4x4 matrixThis = *this;
                MultiplyMatrix(matrixThis, matrixA);
            }
            // the upper three rows, in float
            operator Matrix3x4<float>()
            {
                Matrix3x4<float> narrowed(Matrix3x4<float>::NoInit);
                narrowed.M[0][0] = (float)this->M[0][0];
                narrowed.M[0][1] = (float)this->M[0][1];
                narrowed.M[0][2] = (float)this->M[0][2];
                narrowed.M[0][3] = (float)this->M[0][3];
                narrowed.M[1][0] = (float)this->M[1][0];
                narrowed.M[1][1] = (float)this->M[1][1];
                narrowed.M[1][2] = (float)this->M[1][2];
                narrowed.M[1][3] = (float)this->M[1][3];
                narrowed.M[2][0] = (float)this->M[2][0];
                narrowed.M[2][1] = (float)this->M[2][1];
                narrowed.M[2][2] = (float)this->M[2][2];
                narrowed.M[2][3] = (float)this->M[2][3];
                return narrowed;

            }
        };
    }

    template <class Element>
    class Ptr;

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0 to 5 and their names)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const = 0;
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
            virtual void SetMatrix(const Render::Matrix2x4<float>&);
            virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
            virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
        };

        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class): only its size is known here
                    class Object
                    {
                    private:
                        uint8_t unknown000[0x40];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members)
                    class Vector3D : public fl::Object
                    {
                    public:
                        double x;
                        double y;
                        double z;
                    };

                    // src: PDB 1.10.155 (class, base, members, prependRotation and its parameters)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void prependRotation(const Value& result, double degrees, Vector3D* axis, Vector3D* pivotPoint);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D.prependRotation(): the rotation by degrees about axis through pivotPoint
                    // (each the origin when not given) is prepended (a point is rotated first, then transformed by the
                    // matrix); the display object the matrix belongs to, if any, takes the new matrix on.
                    void Matrix3D::prependRotation(const Value& result, double degrees, Vector3D* axis,
                                                   Vector3D* pivotPoint)
                    {
                        Render::Point3<double> sfaxis;
                        sfaxis = axis ? Render::Point3<double>(axis->x, axis->y, axis->z)
                                      : Render::Point3<double>(0, 0, 0);

                        Render::Point3<double> sfpivot;
                        sfpivot = pivotPoint ? Render::Point3<double>(pivotPoint->x, pivotPoint->y, pivotPoint->z)
                                             : Render::Point3<double>(0, 0, 0);

                        mat4.Prepend(Render::Matrix4x4<double>::Rotation(degrees * 3.14159265358979323846 / 180.0,
                                                                         sfaxis, sfpivot));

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
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_prependRotation

// @f4 0x1423d2d20  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.cpp:420
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_prependScale {
// src: PC_PDB_2019 0x1423d2d20 (function name)
// src: PDB 1.10.155 (class, member, method, enumerator, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class Element>
        class Matrix2x4;
        class TreeNode;

        namespace ContextImpl
        {
            class Context;
        }

        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member). The float form's rows start on a 16-byte boundary, as the library declares it for
        // its SIMD builds.
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set)
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Matrix3x4(NoInitType) {}
            Matrix3x4(const Matrix3x4& mat) { *this = mat; }

            const Matrix3x4& operator=(const Matrix3x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear,
        // MultiplyMatrix, MultiplyMatrix_NonOpt and its parameters, Scaling and its parameters, Append and Prepend
        // with their parameter and local, the conversion to Matrix3x4<float>)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Matrix4x4() { SetIdentity(); }
            Matrix4x4(const Matrix4x4& mat) { *this = mat; }

            const Matrix4x4& operator=(const Matrix4x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix4x4& mat) { Set(&mat.M[0][0], 16); }
            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
                this->M[3][3] = 1;
            }

            // MultiplyMatrix_NonOpt is defined here in the class; the game's code calls its out-of-line copy (src:
            // PC_PDB_2019 0x1423cb0b0).
            void MultiplyMatrix(const Matrix4x4& m1, const Matrix4x4& m2) { MultiplyMatrix_NonOpt(m1, m2); }

            // this = m1 * m2
            void MultiplyMatrix_NonOpt(const Matrix4x4& m1, const Matrix4x4& m2)
            {
                this->M[0][0] = m1.M[0][0] * m2.M[0][0] + m1.M[0][1] * m2.M[1][0] + m1.M[0][2] * m2.M[2][0] + m1.M[0][3] * m2.M[3][0];
                this->M[0][1] = m1.M[0][0] * m2.M[0][1] + m1.M[0][1] * m2.M[1][1] + m1.M[0][2] * m2.M[2][1] + m1.M[0][3] * m2.M[3][1];
                this->M[0][2] = m1.M[0][0] * m2.M[0][2] + m1.M[0][1] * m2.M[1][2] + m1.M[0][2] * m2.M[2][2] + m1.M[0][3] * m2.M[3][2];
                this->M[0][3] = m1.M[0][0] * m2.M[0][3] + m1.M[0][1] * m2.M[1][3] + m1.M[0][2] * m2.M[2][3] + m1.M[0][3] * m2.M[3][3];

                this->M[1][0] = m1.M[1][0] * m2.M[0][0] + m1.M[1][1] * m2.M[1][0] + m1.M[1][2] * m2.M[2][0] + m1.M[1][3] * m2.M[3][0];
                this->M[1][1] = m1.M[1][0] * m2.M[0][1] + m1.M[1][1] * m2.M[1][1] + m1.M[1][2] * m2.M[2][1] + m1.M[1][3] * m2.M[3][1];
                this->M[1][2] = m1.M[1][0] * m2.M[0][2] + m1.M[1][1] * m2.M[1][2] + m1.M[1][2] * m2.M[2][2] + m1.M[1][3] * m2.M[3][2];
                this->M[1][3] = m1.M[1][0] * m2.M[0][3] + m1.M[1][1] * m2.M[1][3] + m1.M[1][2] * m2.M[2][3] + m1.M[1][3] * m2.M[3][3];

                this->M[2][0] = m1.M[2][0] * m2.M[0][0] + m1.M[2][1] * m2.M[1][0] + m1.M[2][2] * m2.M[2][0] + m1.M[2][3] * m2.M[3][0];
                this->M[2][1] = m1.M[2][0] * m2.M[0][1] + m1.M[2][1] * m2.M[1][1] + m1.M[2][2] * m2.M[2][1] + m1.M[2][3] * m2.M[3][1];
                this->M[2][2] = m1.M[2][0] * m2.M[0][2] + m1.M[2][1] * m2.M[1][2] + m1.M[2][2] * m2.M[2][2] + m1.M[2][3] * m2.M[3][2];
                this->M[2][3] = m1.M[2][0] * m2.M[0][3] + m1.M[2][1] * m2.M[1][3] + m1.M[2][2] * m2.M[2][3] + m1.M[2][3] * m2.M[3][3];

                this->M[3][0] = m1.M[3][0] * m2.M[0][0] + m1.M[3][1] * m2.M[1][0] + m1.M[3][2] * m2.M[2][0] + m1.M[3][3] * m2.M[3][0];
                this->M[3][1] = m1.M[3][0] * m2.M[0][1] + m1.M[3][1] * m2.M[1][1] + m1.M[3][2] * m2.M[2][1] + m1.M[3][3] * m2.M[3][1];
                this->M[3][2] = m1.M[3][0] * m2.M[0][2] + m1.M[3][1] * m2.M[1][2] + m1.M[3][2] * m2.M[2][2] + m1.M[3][3] * m2.M[3][2];
                this->M[3][3] = m1.M[3][0] * m2.M[0][3] + m1.M[3][1] * m2.M[1][3] + m1.M[3][2] * m2.M[2][3] + m1.M[3][3] * m2.M[3][3];

            }

            static Matrix4x4 Scaling(Element sX, Element sY, Element sZ)
            {
                Matrix4x4 scaled;
                scaled.M[0][0] = sX;
                scaled.M[1][1] = sY;
                scaled.M[2][2] = sZ;
                return scaled;
            }

            // this = matrixA * this
            void Append(const Matrix4x4& matrixA)
            {
                Matrix4x4 matrixThis = *this;
                MultiplyMatrix(matrixA, matrixThis);
            }

            // this = this * matrixA
            void Prepend(const Matrix4x4& matrixA)
            {
                Matrix4x4 matrixThis = *this;
                MultiplyMatrix(matrixThis, matrixA);
            }
            // the upper three rows, in float
            operator Matrix3x4<float>()
            {
                Matrix3x4<float> narrowed(Matrix3x4<float>::NoInit);
                narrowed.M[0][0] = (float)this->M[0][0];
                narrowed.M[0][1] = (float)this->M[0][1];
                narrowed.M[0][2] = (float)this->M[0][2];
                narrowed.M[0][3] = (float)this->M[0][3];
                narrowed.M[1][0] = (float)this->M[1][0];
                narrowed.M[1][1] = (float)this->M[1][1];
                narrowed.M[1][2] = (float)this->M[1][2];
                narrowed.M[1][3] = (float)this->M[1][3];
                narrowed.M[2][0] = (float)this->M[2][0];
                narrowed.M[2][1] = (float)this->M[2][1];
                narrowed.M[2][2] = (float)this->M[2][2];
                narrowed.M[2][3] = (float)this->M[2][3];
                return narrowed;

            }
        };
    }

    template <class Element>
    class Ptr;

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0 to 5 and their names)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const = 0;
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
            virtual void SetMatrix(const Render::Matrix2x4<float>&);
            virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
            virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
        };

        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class): only its size is known here
                    class Object
                    {
                    private:
                        uint8_t unknown000[0x40];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members, prependScale and its parameters)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void prependScale(const Value& result, double xScale, double yScale, double zScale);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D.prependScale(): the scaling is prepended (a point is scaled first, then
                    // transformed by the matrix); the display object the matrix belongs to, if any, takes the new
                    // matrix on.
                    void Matrix3D::prependScale(const Value& result, double xScale, double yScale, double zScale)
                    {
                        mat4.Prepend(Render::Matrix4x4<double>::Scaling(xScale, yScale, zScale));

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
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_prependScale

// @f4 0x1423d2f80  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.cpp:434
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_prependTranslation {
// src: PC_PDB_2019 0x1423d2f80 (function name)
// src: PDB 1.10.155 (class, member, method, enumerator, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class Element>
        class Matrix2x4;
        class TreeNode;

        namespace ContextImpl
        {
            class Context;
        }

        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member). The float form's rows start on a 16-byte boundary, as the library declares it for
        // its SIMD builds.
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set)
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Matrix3x4(NoInitType) {}
            Matrix3x4(const Matrix3x4& mat) { *this = mat; }

            const Matrix3x4& operator=(const Matrix3x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear,
        // MultiplyMatrix, MultiplyMatrix_NonOpt and its parameters, Translation and its parameters, Append and Prepend
        // with their parameter and local, the conversion to Matrix3x4<float>)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Matrix4x4() { SetIdentity(); }
            Matrix4x4(const Matrix4x4& mat) { *this = mat; }

            const Matrix4x4& operator=(const Matrix4x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix4x4& mat) { Set(&mat.M[0][0], 16); }
            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
                this->M[3][3] = 1;
            }

            // MultiplyMatrix_NonOpt is defined here in the class; the game's code calls its out-of-line copy (src:
            // PC_PDB_2019 0x1423cb0b0).
            void MultiplyMatrix(const Matrix4x4& m1, const Matrix4x4& m2) { MultiplyMatrix_NonOpt(m1, m2); }

            // this = m1 * m2
            void MultiplyMatrix_NonOpt(const Matrix4x4& m1, const Matrix4x4& m2)
            {
                this->M[0][0] = m1.M[0][0] * m2.M[0][0] + m1.M[0][1] * m2.M[1][0] + m1.M[0][2] * m2.M[2][0] + m1.M[0][3] * m2.M[3][0];
                this->M[0][1] = m1.M[0][0] * m2.M[0][1] + m1.M[0][1] * m2.M[1][1] + m1.M[0][2] * m2.M[2][1] + m1.M[0][3] * m2.M[3][1];
                this->M[0][2] = m1.M[0][0] * m2.M[0][2] + m1.M[0][1] * m2.M[1][2] + m1.M[0][2] * m2.M[2][2] + m1.M[0][3] * m2.M[3][2];
                this->M[0][3] = m1.M[0][0] * m2.M[0][3] + m1.M[0][1] * m2.M[1][3] + m1.M[0][2] * m2.M[2][3] + m1.M[0][3] * m2.M[3][3];

                this->M[1][0] = m1.M[1][0] * m2.M[0][0] + m1.M[1][1] * m2.M[1][0] + m1.M[1][2] * m2.M[2][0] + m1.M[1][3] * m2.M[3][0];
                this->M[1][1] = m1.M[1][0] * m2.M[0][1] + m1.M[1][1] * m2.M[1][1] + m1.M[1][2] * m2.M[2][1] + m1.M[1][3] * m2.M[3][1];
                this->M[1][2] = m1.M[1][0] * m2.M[0][2] + m1.M[1][1] * m2.M[1][2] + m1.M[1][2] * m2.M[2][2] + m1.M[1][3] * m2.M[3][2];
                this->M[1][3] = m1.M[1][0] * m2.M[0][3] + m1.M[1][1] * m2.M[1][3] + m1.M[1][2] * m2.M[2][3] + m1.M[1][3] * m2.M[3][3];

                this->M[2][0] = m1.M[2][0] * m2.M[0][0] + m1.M[2][1] * m2.M[1][0] + m1.M[2][2] * m2.M[2][0] + m1.M[2][3] * m2.M[3][0];
                this->M[2][1] = m1.M[2][0] * m2.M[0][1] + m1.M[2][1] * m2.M[1][1] + m1.M[2][2] * m2.M[2][1] + m1.M[2][3] * m2.M[3][1];
                this->M[2][2] = m1.M[2][0] * m2.M[0][2] + m1.M[2][1] * m2.M[1][2] + m1.M[2][2] * m2.M[2][2] + m1.M[2][3] * m2.M[3][2];
                this->M[2][3] = m1.M[2][0] * m2.M[0][3] + m1.M[2][1] * m2.M[1][3] + m1.M[2][2] * m2.M[2][3] + m1.M[2][3] * m2.M[3][3];

                this->M[3][0] = m1.M[3][0] * m2.M[0][0] + m1.M[3][1] * m2.M[1][0] + m1.M[3][2] * m2.M[2][0] + m1.M[3][3] * m2.M[3][0];
                this->M[3][1] = m1.M[3][0] * m2.M[0][1] + m1.M[3][1] * m2.M[1][1] + m1.M[3][2] * m2.M[2][1] + m1.M[3][3] * m2.M[3][1];
                this->M[3][2] = m1.M[3][0] * m2.M[0][2] + m1.M[3][1] * m2.M[1][2] + m1.M[3][2] * m2.M[2][2] + m1.M[3][3] * m2.M[3][2];
                this->M[3][3] = m1.M[3][0] * m2.M[0][3] + m1.M[3][1] * m2.M[1][3] + m1.M[3][2] * m2.M[2][3] + m1.M[3][3] * m2.M[3][3];

            }

            static Matrix4x4 Translation(Element tX, Element tY, Element tZ)
            {
                Matrix4x4 shifted;
                shifted.M[0][3] = tX;
                shifted.M[1][3] = tY;
                shifted.M[2][3] = tZ;
                return shifted;
            }

            // this = matrixA * this
            void Append(const Matrix4x4& matrixA)
            {
                Matrix4x4 matrixThis = *this;
                MultiplyMatrix(matrixA, matrixThis);
            }

            // this = this * matrixA
            void Prepend(const Matrix4x4& matrixA)
            {
                Matrix4x4 matrixThis = *this;
                MultiplyMatrix(matrixThis, matrixA);
            }
            // the upper three rows, in float
            operator Matrix3x4<float>()
            {
                Matrix3x4<float> narrowed(Matrix3x4<float>::NoInit);
                narrowed.M[0][0] = (float)this->M[0][0];
                narrowed.M[0][1] = (float)this->M[0][1];
                narrowed.M[0][2] = (float)this->M[0][2];
                narrowed.M[0][3] = (float)this->M[0][3];
                narrowed.M[1][0] = (float)this->M[1][0];
                narrowed.M[1][1] = (float)this->M[1][1];
                narrowed.M[1][2] = (float)this->M[1][2];
                narrowed.M[1][3] = (float)this->M[1][3];
                narrowed.M[2][0] = (float)this->M[2][0];
                narrowed.M[2][1] = (float)this->M[2][1];
                narrowed.M[2][2] = (float)this->M[2][2];
                narrowed.M[2][3] = (float)this->M[2][3];
                return narrowed;

            }
        };
    }

    template <class Element>
    class Ptr;

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0 to 5 and their names)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const = 0;
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
            virtual void SetMatrix(const Render::Matrix2x4<float>&);
            virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
            virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
        };

        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class): only its size is known here
                    class Object
                    {
                    private:
                        uint8_t unknown000[0x40];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members, prependTranslation and its parameters)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void prependTranslation(const Value& result, double x, double y, double z);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D.prependTranslation(): the translation is prepended (a point is moved first,
                    // then transformed by the matrix); the display object the matrix belongs to, if any, takes the new
                    // matrix on.
                    void Matrix3D::prependTranslation(const Value& result, double x, double y, double z)
                    {
                        mat4.Prepend(Render::Matrix4x4<double>::Translation(x, y, z));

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
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_prependTranslation

// @f4 0x1423d6d80  Scaleform/gfx/as3/obj/geom/as3_obj_geom_matrix3d.cpp:508
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_transpose {
// src: PC_PDB_2019 0x1423d6d80 (function name)
// src: PDB 1.10.155 (class, member, method, enumerator, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        template <class Element>
        class Matrix2x4;
        class TreeNode;

        namespace ContextImpl
        {
            class Context;
        }

        template <class Element>
        class Matrix3x4Data;

        // src: PDB 1.10.155 (member). The float form's rows start on a 16-byte boundary, as the library declares it for
        // its SIMD builds.
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set)
        template <class Element>
        class Matrix3x4 : public Matrix3x4Data<Element>
        {
        public:
            enum NoInitType
            {
                NoInit
            };

            Matrix3x4(NoInitType) {}
            Matrix3x4(const Matrix3x4& mat) { *this = mat; }

            const Matrix3x4& operator=(const Matrix3x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix3x4& mat) { Set(&mat.M[0][0], 12); }
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, Transpose, the conversion to Matrix3x4<float>)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            void Transpose();

            // the upper three rows, in float
            operator Matrix3x4<float>()
            {
                Matrix3x4<float> narrowed(Matrix3x4<float>::NoInit);
                narrowed.M[0][0] = (float)this->M[0][0];
                narrowed.M[0][1] = (float)this->M[0][1];
                narrowed.M[0][2] = (float)this->M[0][2];
                narrowed.M[0][3] = (float)this->M[0][3];
                narrowed.M[1][0] = (float)this->M[1][0];
                narrowed.M[1][1] = (float)this->M[1][1];
                narrowed.M[1][2] = (float)this->M[1][2];
                narrowed.M[1][3] = (float)this->M[1][3];
                narrowed.M[2][0] = (float)this->M[2][0];
                narrowed.M[2][1] = (float)this->M[2][1];
                narrowed.M[2][2] = (float)this->M[2][2];
                narrowed.M[2][3] = (float)this->M[2][3];
                return narrowed;

            }
        };
    }

    template <class Element>
    class Ptr;

    namespace GFx
    {
        // src: PDB 1.10.155 (virtual slots 0 to 5 and their names)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
            virtual Ptr<Render::TreeNode> CreateRenderNode(Render::ContextImpl::Context&) const = 0;
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
            virtual void SetMatrix(const Render::Matrix2x4<float>&);
            virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
            virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
        };

        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class): only its size is known here
                    class Object
                    {
                    private:
                        uint8_t unknown000[0x40];
                    };
                }

                namespace fl_geom
                {
                    // src: PDB 1.10.155 (class, base, members, transpose and its parameter)
                    class Matrix3D : public fl::Object
                    {
                    public:
                        void transpose(const Value& result);

                    private:
                        Render::Matrix4x4<double> mat4;
                        DisplayObject* pDispObj;
                    };

                    // ActionScript's Matrix3D.transpose(): the matrix is transposed in place, and the display object it
                    // belongs to, if any, takes it on.
                    void Matrix3D::transpose(const Value& result)
                    {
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
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_transpose
