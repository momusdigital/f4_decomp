#include "f4_common.h"
#include <new>

// src: PC_PDB_2019 0x14214e8b0 (function name, parameter names, local names primsize, frameRect, blendprimsize)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class RefCountImplCore: vptr and RefCount)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    // src: PDB 1.10.155 (class RefCountImpl: the reference count with non-virtual AddRef and Release, both kept in the library)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class RefCountVImpl: the same count with virtual AddRef and Release at slots 0x008 and 0x010)
    class RefCountVImpl : public RefCountImplCore
    {
    public:
        virtual void AddRef();
        virtual void Release();
    };

    // src: PDB 1.10.155 (class templates RefCountBaseStatImpl and RefCountBase: the statistics tag only selects the allocation class, no members)
    template <class BaseT, int StatTag>
    class RefCountBaseStatImpl : public BaseT
    {
    };

    template <class Counted, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; built from a pointer it takes a reference, assigned from a reference it keeps that one)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* p) : pObject(p) { if (pObject) pObject->AddRef(); }
        Ptr(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr() { if (pObject) pObject->Release(); }

        __forceinline Ptr& operator=(T& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (struct templates ArrayData, ArrayDataBase, ArrayConstPolicy and class template ArrayBase: only what the blend stack needs)
    template <int MinCap, int Gran, bool NoShrink>
    struct ArrayConstPolicy
    {
        size_t Capacity;
    };

    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef T ValueType;

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    template <class DataT>
    class ArrayBase
    {
    public:
        typedef typename DataT::ValueType ValueType;

        size_t GetSize() const { return Data.Size; }
        ValueType& operator[](size_t index) { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        void PushBack(const ValueType& val)
        {
            Data.ResizeNoConstruct(this, Data.Size + 1);
            new (&Data.Data[Data.Size - 1]) ValueType(val);
        }

        DataT Data;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template Rect, written after the Scaleform GFx 4.3 source: the corners sit in a data base whose float form is 16-byte aligned)
        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            using RectData<T>::x1;
            using RectData<T>::y1;
            using RectData<T>::x2;
            using RectData<T>::y2;

            Rect(T left, T top, T right, T bottom) { x1 = left; y1 = top; x2 = right; y2 = bottom; }
        };

        // src: PDB 1.10.155 (class template Size)
        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(T w, T h) : Width(w), Height(h) {}
            Size(const Size<T>& sz) : Width(sz.Width), Height(sz.Height) {}

            T Width;
            T Height;
        };

        typedef Size<unsigned long> ImageSize;

        // src: PDB 1.10.155 (class template Matrix2x4, written after the Scaleform GFx 4.3 source: the data sits in a base so the float form can be 16-byte aligned; only the scale and translation accessors are used here)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            const T& Sx() const { return M[0][0]; }
            const T& Sy() const { return M[1][1]; }
            const T& Tx() const { return M[0][3]; }
            const T& Ty() const { return M[1][3]; }
        };

        // src: PDB 1.10.155 (enum BlendMode)
        enum BlendMode
        {
            Blend_None = 0,
            Blend_Normal = 1,
            Blend_Layer = 2,
            Blend_Alpha = 11,
            Blend_Erase = 12,
            Blend_Ignore = 0x13
        };

        // src: PDB 1.10.155 (class BlendState: the static test of which blend modes need a render target of their own)
        class BlendState
        {
        public:
            static bool IsTargetAllocationNeededForBlendMode(BlendMode mode);
        };

        // src: PDB 1.10.155 (BGSTextureUseDebug, a namespace of the library's Bethesda additions)
        namespace BGSTextureUseDebug
        {
            void LogTextureUse(const char* name, const Size<unsigned long>& size);
        }

        // src: PDB 1.10.155 (class Color: the raw value; the copy constructor is user-declared)
        class Color
        {
        public:
            Color() : Raw(0) {}
            Color(unsigned long c) : Raw(c) {}
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned long Raw;
        };

        // src: PDB 1.10.155 (class RenderBuffer: a RefCountVImpl)
        class RenderBuffer : public RefCountVImpl
        {
        public:
            unsigned char unknown010[0x18];
        };

        // src: PDB 1.10.155 (class RenderTarget: a RenderBuffer)
        class RenderTarget : public RenderBuffer
        {
        public:
            ImageSize BufferSize;
        };

        // src: PDB 1.10.155 (class RenderQueueProcessor: the filter emit mode sits at +0x30)
        class RenderQueueProcessor
        {
        public:
            enum QueueProcessFilter
            {
                QPF_All = 0,
                QPF_CacheableOnly = 1
            };

            void SetQueueEmitFilter(QueueProcessFilter mode) { EmitFilter = mode; }

            unsigned char unknown000[0x30];
            QueueProcessFilter EmitFilter;
        };

        // src: PDB 1.10.155 (class RenderQueueItem::Interface: the polymorphic interface a queued primitive offers; only its vptr matters here)
        class RenderQueueItem
        {
        public:
            class Interface
            {
            public:
                virtual ~Interface();
            };
        };

        // src: PDB 1.10.155 (struct MatrixPoolImpl::DataHeader, EntryHandle and the element size table: the 2D matrix follows the header at a table offset)
        namespace MatrixPoolImpl
        {
            struct DataHeader
            {
                void* pHandle;
                unsigned long RefCount;
                short DataPageOffset;
                unsigned char UnitSize;
                unsigned char Format;
            };

            struct EntryHandle
            {
                DataHeader* pHeader;
            };

            struct ElementsInfo
            {
                unsigned char Offsets[5];
            };

            // The file-static element size table has no name in the shared map.
            extern const ElementsInfo Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[16];

            class HMatrix
            {
            public:
                const Matrix2x4<float>& GetMatrix2D() const
                {
                    const DataHeader* h = pHandle->pHeader;
                    return *(const Matrix2x4<float>*)((const char*)(h + 1) + (Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[h->Format & 0xf].Offsets[4] << 4));
                }

                EntryHandle* pHandle;
            };
        }

        // src: PDB 1.10.155 (class CacheablePrimitive: the cache state, the area matrices and the mask flag)
        class CacheablePrimitive : public RefCountBase<CacheablePrimitive, 67>, public RenderQueueItem::Interface
        {
        public:
            enum CacheState
            {
                Cache_Uncached,
                Cache_PreTarget,
                Cache_Target
            };

            CacheState GetCacheState() const { return Caching; }
            bool GetMaskPresent() const { return MaskPresent; }
            const MatrixPoolImpl::HMatrix& GetAreaMatrix() const { return PrimitiveArea.Data.Data[0]; }

            CacheState Caching;                         // +0x18
            unsigned char gap01c[0x14];
            ArrayBase<ArrayDataBase<MatrixPoolImpl::HMatrix, AllocatorLH<MatrixPoolImpl::HMatrix, 2>, ArrayConstPolicy<0, 8, false> > > PrimitiveArea;  // +0x30
            bool MaskPresent;                           // +0x48
        };

        // src: PDB 1.10.155 (class BlendPrimitive: the cacheable primitive plus its blend mode)
        class BlendPrimitive : public CacheablePrimitive
        {
        public:
            BlendMode GetBlendMode() const { return BlendModeValue; }

            BlendMode BlendModeValue;                   // +0x50
        };

        // The function-name string the library's state check passes has no name in the shared map.
        extern const char str_Scaleform_Render_ShaderHAL_class_Scalefo[];
        // The function-local "warned" flag of the once-only warning has no name in the shared map.
        extern bool Scaleform_Render_ShaderHAL_warned_2;

        // src: PDB 1.10.155 (class HAL: the virtual slots are named by the library's names where used here, the others by their offset)
        class HAL : public RefCountBase<HAL, 65>
        {
        public:
            enum HALStateFlags
            {
                HS_InDisplay = 0x00008,
                HS_InRenderTarget = 0x00010,
                HS_InCachedBlend = 0x00200,
                HS_InCachedTarget = 0x00300
            };

            enum PushRenderTargetFlags
            {
                PRT_NoClear = 1
            };

            struct BlendStackEntry
            {
                Ptr<BlendPrimitive> pPrimitive;
                Ptr<RenderTarget> pRenderTarget;
                Ptr<RenderTarget> pLayerAlpha;
                bool LayerAlphaCleared;
                bool NoLayerParent;
            };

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
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;
            virtual void unknown0b8();
            virtual void PushRenderTarget(const Rect<float>& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = Color(0)) = 0;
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
            virtual void PushBlendMode(BlendPrimitive* prim);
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
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual RenderQueueProcessor& GetRQProcessor();

            void applyBlendMode(BlendMode mode, bool sfmode, bool forceAc);

            // src: PDB 1.10.155 (HAL::checkState_EmitWarnings; the shared map has no name at this address)
            void checkState_EmitWarnings(unsigned stateFlags, const char* funcName);

            bool checkState(unsigned stateFlags, const char* funcName)
            {
                if ((HALState & stateFlags) != stateFlags)
                {
                    checkState_EmitWarnings(stateFlags, funcName);
                    return false;
                }
                return true;
            }

            unsigned HALState;                          // +0x10
            unsigned char gap014[0x22c];
            ArrayBase<ArrayDataBase<BlendStackEntry, AllocatorLH<BlendStackEntry, 2>, ArrayConstPolicy<0, 8, true> > > BlendModeStack;   // +0x240
            unsigned char gap258[0x50];
            int CacheableIndex;                         // +0x2a8
            unsigned char gap2ac[0x84];
        };

        // src: PDB 1.10.155 (class ShaderInterface and ShaderManager: only named, their members are not touched here)
        namespace D3D1x
        {
            class ShaderInterface
            {
            public:
                unsigned char unknown000[0x1148];
            };

            class ShaderManager
            {
            public:
                unsigned char unknown000[0x37170];
            };
        }

        // src: PDB 1.10.155 (class template ShaderHAL: the shader state; PushBlendMode overrides the HAL's slot at +0x138)
        template <class SManagerT, class SInterfaceT>
        class ShaderHAL : public HAL
        {
        public:
            virtual void PushBlendMode(BlendPrimitive* prim);

            unsigned char unknown330[0x28];
            SManagerT SManager;                         // +0x358
            SInterfaceT ShaderData;                     // +0x374c8
        };

        // src: PC_PDB_2019 0x14214e8b0 (function name, parameter names)
        template <>
        void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::PushBlendMode(BlendPrimitive* prim)
        {
            if (!checkState(HS_InDisplay, str_Scaleform_Render_ShaderHAL_class_Scalefo))
                return;

            BlendMode mode = prim->GetBlendMode();
            BlendStackEntry pushed = {prim, 0, 0, false, false};
            BlendModeStack.PushBack(pushed);

            // Already inside a cached blend target: nothing more to do.
            if (HALState & HS_InCachedTarget)
                return;

            BlendStackEntry& top = BlendModeStack.Back();
            if (BlendState::IsTargetAllocationNeededForBlendMode(prim->GetBlendMode()))
            {
                if (prim->GetCacheState() == CacheablePrimitive::Cache_Uncached)
                {
                    const Matrix2x4<float>& m = top.pPrimitive->GetAreaMatrix().GetMatrix2D();
                    ImageSize primsize((unsigned long)m.Sx(), (unsigned long)m.Sy());
                    BGSTextureUseDebug::LogTextureUse("PushBlendMode-Uncached", primsize);
                    top.pRenderTarget = *CreateTempRenderTarget(primsize, prim->GetMaskPresent());

                    if (top.pRenderTarget)
                    {
                        Rect<float> frameRect(m.Tx(), m.Ty(), m.Tx() + m.Sx(), m.Ty() + m.Sy());
                        PushRenderTarget(frameRect, top.pRenderTarget);
                    }

                    if (prim->GetBlendMode() == Blend_Layer)
                    {
                        ImageSize blendprimsize((unsigned long)m.Sx(), (unsigned long)m.Sy());
                        BGSTextureUseDebug::LogTextureUse("PushBlendMode-Layer", blendprimsize);
                        top.pLayerAlpha = *CreateTempRenderTarget(blendprimsize, false);
                    }

                    mode = Blend_Normal;
                }
                else
                {
                    HALState |= HS_InCachedBlend;
                    CacheableIndex = (int)BlendModeStack.GetSize() - 1;
                    GetRQProcessor().SetQueueEmitFilter(RenderQueueProcessor::QPF_CacheableOnly);
                    return;
                }
            }
            else if (prim->GetBlendMode() == Blend_Alpha || prim->GetBlendMode() == Blend_Erase)
            {
                int parentLayerIndex = (int)(BlendModeStack.GetSize() - 1);
                while (parentLayerIndex >= 0 && BlendModeStack[parentLayerIndex].pPrimitive->GetBlendMode() != Blend_Layer)
                    parentLayerIndex--;

                if (!Scaleform_Render_ShaderHAL_warned_2)
                    Scaleform_Render_ShaderHAL_warned_2 = parentLayerIndex < 0;

                if (parentLayerIndex >= 0)
                {
                    BlendStackEntry& parent = BlendModeStack[parentLayerIndex];
                    const Matrix2x4<float>& m = parent.pPrimitive->GetAreaMatrix().GetMatrix2D();
                    Rect<float> frameRect(m.Tx(), m.Ty(), m.Tx() + m.Sx(), m.Ty() + m.Sy());

                    PushRenderTarget(frameRect, parent.pLayerAlpha, parent.LayerAlphaCleared ? PRT_NoClear : 0,
                        prim->GetMaskPresent() ? 0 : 0xff000000);

                    parent.LayerAlphaCleared = true;
                }
                else
                {
                    mode = Blend_Ignore;
                    top.NoLayerParent = true;
                }
            }

            applyBlendMode(mode, false, (HALState & HS_InRenderTarget) != 0);
        }
    }
}
