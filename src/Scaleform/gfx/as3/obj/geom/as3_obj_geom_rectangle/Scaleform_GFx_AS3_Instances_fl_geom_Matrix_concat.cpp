#include "f4_common.h"

// src: PC_PDB_2019 0x1423ce110 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template Matrix2x4, its data base, the default constructor, SetIdentity, the elements, Append)
    namespace Render
    {
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            inline Matrix2x4();
            inline Matrix2x4(const Matrix2x4& source);

            const T& Sx() const { return M[0][0]; }
            T& Sx() { return M[0][0]; }
            const T& Shx() const { return M[0][1]; }
            T& Shx() { return M[0][1]; }
            const T& Tx() const { return M[0][3]; }
            T& Tx() { return M[0][3]; }
            const T& Shy() const { return M[1][0]; }
            T& Shy() { return M[1][0]; }
            const T& Sy() const { return M[1][1]; }
            T& Sy() { return M[1][1]; }
            const T& Ty() const { return M[1][3]; }
            T& Ty() { return M[1][3]; }

            inline void SetMatrix(const Matrix2x4& source);
            void SetIdentity();

            Matrix2x4& Append(const Matrix2x4& other);
            Matrix2x4& Append_NonOpt(const Matrix2x4& m);
        };

        template <class T>
        inline Matrix2x4<T>::Matrix2x4()
        {
            SetIdentity();
        }

        template <class T>
        inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T>& source)
        {
            SetMatrix(source);
        }

        template <class T>
        inline void Matrix2x4<T>::SetMatrix(const Matrix2x4<T>& source)
        {
            M[0][0] = source.M[0][0];
            M[0][1] = source.M[0][1];
            M[0][2] = source.M[0][2];
            M[0][3] = source.M[0][3];
            M[1][0] = source.M[1][0];
            M[1][1] = source.M[1][1];
            M[1][2] = source.M[1][2];
            M[1][3] = source.M[1][3];
        }

        // Set the Matrix2x4 to identity.
        template <class T>
        void Matrix2x4<T>::SetIdentity()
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

        // Concatenate the current matrix and m.  When transforming points, the original transformation happens first, then m.
        template <class T>
        Matrix2x4<T>& Matrix2x4<T>::Append(const Matrix2x4<T>& other)
        {
            return Append_NonOpt(other);
        }

        template <class T>
        Matrix2x4<T>& Matrix2x4<T>::Append_NonOpt(const Matrix2x4<T>& m)
        {
            Matrix2x4 prior = *this;
            M[0][0] = m.M[0][0] * prior.M[0][0] + m.M[0][1] * prior.M[1][0];
            M[1][0] = m.M[1][0] * prior.M[0][0] + m.M[1][1] * prior.M[1][0];
            M[0][1] = m.M[0][0] * prior.M[0][1] + m.M[0][1] * prior.M[1][1];
            M[1][1] = m.M[1][0] * prior.M[0][1] + m.M[1][1] * prior.M[1][1];
            M[0][2] = 0;
            M[1][2] = 0;
            M[0][3] = m.M[0][0] * prior.M[0][3] + m.M[0][1] * prior.M[1][3] + m.M[0][3];
            M[1][3] = m.M[1][0] * prior.M[0][3] + m.M[1][1] * prior.M[1][3] + m.M[1][3];
            return *this;
        }
    }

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

        // src: PDB 1.10.155 (class, base)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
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
            class Value;
            class Class;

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

            // src: PDB 1.10.155 (class, the error record, the error identifier, the throw method); the members are gaps
            class VM
            {
            public:
                // src: PDB 1.10.155 (enumeration, the null to object conversion error)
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

                // the map names this call ThrowUninitializedError (the PDB: ThrowTypeError); the shared map's name is what the
                // checker binds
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
                    typedef Render::Matrix2x4<double> Matrix2DDouble;

                    // src: PDB 1.10.155 (class, base, members a, b, c, d, tx and ty, GetMatrix, SetMatrix, concat)
                    class Matrix : public fl::Object
                    {
                    public:
                        void concat(const Value& result, Matrix* m);

                        void SetMatrix(const Matrix2DDouble& source);
                        Matrix2DDouble GetMatrix() const;

                        double a;
                        double b;
                        double c;
                        double d;
                        double tx;
                        double ty;
                    };

                    // src: PC_PDB_2019 0x1423ca4d0 (function name)
                    // @f4-second-body 0x1423ca4d0
                    Matrix2DDouble Matrix::GetMatrix() const
                    {
                        Matrix2DDouble matrix;

                        matrix.Sx() = a;
                        matrix.Shy() = b;
                        matrix.Shx() = c;
                        matrix.Sy() = d;
                        matrix.Tx() = tx;
                        matrix.Ty() = ty;

                        return matrix;
                    }

                    void Matrix::SetMatrix(const Matrix2DDouble& source)
                    {
                        a = source.Sx();
                        b = source.Shy();
                        c = source.Shx();
                        d = source.Sy();
                        tx = source.Tx();
                        ty = source.Ty();
                    }

                    // written after the Scaleform GFx 4.3 source's structure: the given matrix is appended to this one, in place
                    void Matrix::concat(const Value& result, Matrix* m)
                    {
                        if (!m)
                        {
                            return (GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM())));
                        }
                        Matrix2DDouble current = GetMatrix();
                        current.Append(m->GetMatrix());
                        SetMatrix(current);
                    }
                }
            }
        }
    }
}
