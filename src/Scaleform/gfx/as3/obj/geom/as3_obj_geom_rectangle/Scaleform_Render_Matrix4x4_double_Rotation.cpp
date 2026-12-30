#include "f4_common.h"
#include <math.h>

// src: PC_PDB_2019 0x1423cb730 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class Element>
        class Point3
        {
        public:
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

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear,
        // MultiplyMatrix, MultiplyMatrix_NonOpt and its parameters, Translation, Rotation and its parameters)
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

            // MultiplyMatrix_NonOpt and the two-argument Rotation are defined here in the class; the game's code calls
            // their out-of-line copies (src: PC_PDB_2019 0x1423cb0b0, 0x1423cb890).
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

            static Matrix4x4 Translation(Element shiftX, Element shiftY, Element shiftZ)
            {
                Matrix4x4 shifted;
                shifted.M[0][3] = shiftX;
                shifted.M[1][3] = shiftY;
                shifted.M[2][3] = shiftZ;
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

            static Matrix4x4 Rotation(Element angle, const Point3<Element>& axis, const Point3<Element>& pivot);
        };

        // The rotation by angle about axis through pivot: move pivot to the origin, rotate, move it back.
        template <>
        Matrix4x4<double> Matrix4x4<double>::Rotation(double angle, const Point3<double>& axis,
                                                      const Point3<double>& pivot)
        {
            return Matrix4x4<double>(Translation(-pivot.x, -pivot.y, -pivot.z),
                                     Matrix4x4<double>(Rotation(angle, axis), Translation(pivot.x, pivot.y, pivot.z)));
        }
    }
}