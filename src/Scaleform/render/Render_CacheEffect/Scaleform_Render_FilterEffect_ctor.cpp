#include "f4_common.h"
#include <string.h>
#include <new>
#include <xmmintrin.h>

#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::CacheEffect vftable (unnamed in the symbol map)
extern const void* const Scaleform_Render_CacheEffect_vftable[];
// Scaleform::Render::FilterEffect vftable (unnamed in the symbol map)
extern const void* const Scaleform_Render_FilterEffect_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // stand-in: only the auto-heap allocation (slot 14) is reached here
    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo* pinfo);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountNTSImpl
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;

        void* vfptr;
        mutable int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) : pObject(p)
        {
            if (p)
                p->AddRef();
        }
        Ptr(const Ptr<C>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class BundleEntry;
        class TreeCacheNode;

        class Bundle : public RefCountNTSImpl
        {
        public:
            void RemoveEntry(BundleEntry* entry);
        };

        // stand-in: only the data release (slot 2) is reached here
        class SortKeyInterface
        {
        public:
            virtual void vf00();
            virtual void AddRef(void* data);
            virtual void Release(void* data);
        };

        class FilterSet;

        enum SortKeyType
        {
            SortKey_FilterStart = 8,
            SortKey_FilterEnd = 9
        };

        class SortKey
        {
        public:
            SortKey(SortKeyType type, const FilterSet* filters);
            SortKey(const SortKey& src) : pImpl(src.pImpl), pData(src.pData) { pImpl->AddRef(pData); }
            ~SortKey() { pImpl->Release(pData); }

            SortKeyInterface* pImpl;
            void* pData;
        };

        class BundleEntry
        {
        public:
            ~BundleEntry()
            {
                if (pBundle)
                {
                    Ptr<Bundle> bundle = pBundle;
                    bundle->RemoveEntry(this);
                }
            }

            BundleEntry(TreeCacheNode* pnode, const SortKey& key)
                : pNextPattern(0), pChain(0), ChainHeight(0), Key(key), pBundle(0), pSourceNode(pnode) { Removed = false; }

            BundleEntry* pNextPattern;
            BundleEntry* pChain;
            unsigned ChainHeight;
            SortKey Key;
            Ptr<Bundle> pBundle;
            bool Removed;
            TreeCacheNode* pSourceNode;
        };

        template <class T>
        class Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}

            T x1, y1, x2, y2;
        };

        template <class T>
        class Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }
            Matrix2x4(T v) { M[0][0] = v; M[0][1] = v; M[0][2] = v; M[0][3] = v; M[1][0] = v; M[1][1] = v; M[1][2] = v; M[1][3] = v; }
            void SetIdentity()
            {
                M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
                M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
            }

            __declspec(align(16)) T M[2][4];
        };

        template <class T>
        class Matrix3x4
        {
        public:
            Matrix3x4() { SetIdentity(); }
            void SetIdentity()
            {
                memset(M, 0, sizeof(M));
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
            }

            T M[3][4];
        };

        template <class T>
        class Matrix4x4
        {
        public:
            Matrix4x4() { SetIdentity(); }
            void SetIdentity()
            {
                memset(M, 0, sizeof(M));
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
                M[3][3] = 1;
            }

            T M[4][4];
        };

        class Cxform
        {
        public:
            Cxform();

            float M[2][4];
        };

        class MatrixPoolImpl
        {
        public:
            class DataHeader
            {
            public:
                void Release();

                void* pHandle;
                unsigned RefCount;
                unsigned short unk0C;
                unsigned char unk0E;
                unsigned char Format;
                float Data[4];
            };

            struct HMatrixHandle
            {
                DataHeader* pHeader;
            };

            class HMatrix
            {
            public:
                ~HMatrix()
                {
                    if (pHandle != &GetNullHandle())
                        pHandle->pHeader->Release();
                }

                HMatrix(const HMatrix& src)
                {
                    pHandle = src.pHandle;
                    if (pHandle != &GetNullHandle())
                        pHandle->pHeader->RefCount++;
                }

                static HMatrixHandle& GetNullHandle();

                void SetCxform(const Cxform& cx);
                void SetTextureMatrix(const Matrix2x4<float>& m, unsigned index);
                void SetUserData(const void* data, UPInt size);
                const float* GetUserData() const;

                HMatrixHandle* pHandle;
            };

            class MatrixPool
            {
            public:
                HMatrix CreateMatrix(const Matrix2x4<float>& m, unsigned formatBits);
            };
        };

        enum MaskEffectState
        {
            MES_None,
            MES_Clipped,
            MES_Culled
        };

        class StateData
        {
        public:
            class Interface;

            Interface* pInterface;
            void* pData;
        };

        class State : public StateData
        {
        };

        class FilterState : public State
        {
        public:
            const FilterSet* GetFilters() const;
        };

        enum CacheableBoundResult
        {
            CacheableBound_Failed,
            CacheableBound_Succeeded
        };

        class TreeCacheNode
        {
        public:
            void CalcViewMatrix(Matrix3x4<float>* m, Matrix4x4<float>* m2) const;
            MaskEffectState calcMaskBounds(Rect<float>* maskBounds, Matrix2x4<float>* boundsMatrix, const Matrix3x4<float>& viewMatrix, const Matrix4x4<float>& projMatrix);
            MatrixPoolImpl::MatrixPool& GetMatrixPool() const;
            void CalcCxform(Cxform& cx) const;
            CacheableBoundResult calcCacheableBounds(Rect<float>* bounds, Matrix2x4<float>* boundsMatrix, const Matrix3x4<float>& viewMatrix, const Matrix4x4<float>& projMatrix, Rect<float>* frameRect = 0);
        };

        // stand-in for CacheEffect: its vftable is unnamed, so it is stored here by hand
        class SF_NOVTABLE CacheEffect
        {
        public:
            CacheEffect(CacheEffect* next) : pNext(next), Length(0) {}
            virtual ~CacheEffect() { *reinterpret_cast<const void* const**>(this) = Scaleform_Render_CacheEffect_vftable; }

            CacheEffect* pNext;
            unsigned long Length;
        };

        class SF_NOVTABLE FilterEffect : public CacheEffect
        {
        public:
            FilterEffect(TreeCacheNode* node, const MatrixPoolImpl::HMatrix& m, const FilterState& state, CacheEffect* next);
            virtual ~FilterEffect();

            bool Contributing;
            BundleEntry StartEntry;
            BundleEntry EndEntry;
            MatrixPoolImpl::HMatrix BoundsMatrix;
        };
    }
}

// Scaleform::Render::MatrixPoolImpl::HMatrix::NullHandle
extern Scaleform::Render::MatrixPoolImpl::HMatrixHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
// Scaleform::Render::MatrixPoolImpl element offset table, [format][element] in 16-byte units (unnamed in the symbol map)
extern const unsigned char Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[16][5];

namespace Scaleform
{
    namespace Render
    {
        inline MatrixPoolImpl::HMatrixHandle& MatrixPoolImpl::HMatrix::GetNullHandle()
        {
            return Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;
        }

        inline const float* MatrixPoolImpl::HMatrix::GetUserData() const
        {
            DataHeader* header = pHandle->pHeader;
            return (const float*)((unsigned char*)header->Data + (Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[header->Format & 0xF][4] << 4));
        }

        // src: PC_PDB_2019 0x14244e940
        FilterEffect::FilterEffect(TreeCacheNode* node, const MatrixPoolImpl::HMatrix& m, const FilterState& state, CacheEffect* next)
            : CacheEffect(next), Contributing((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_FilterEffect_vftable, true)),
              StartEntry(node, SortKey(SortKey_FilterStart, state.GetFilters())),
              EndEntry(node, SortKey(SortKey_FilterEnd, 0)),
              BoundsMatrix(m)
        {
            Matrix2x4<float> zero(0.0f);
            BoundsMatrix.SetTextureMatrix(zero, 1);
            BoundsMatrix.SetUserData(m.GetUserData(), sizeof(Matrix2x4<float>));
        }
    }
}
