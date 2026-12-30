#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>

// src: PC_PDB_2019 0x14214dcb0 (function name, local names)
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

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; a pointer or another Ptr is taken with a reference, a reference
    // as it is). Written after the Scaleform GFx 4.3 source.
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* p)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }
        Ptr(const Ptr<T>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr() { if (pObject) pObject->Release(); }

        const Ptr<T>& operator=(T* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }
        const Ptr<T>& operator=(const Ptr<T>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }
        const Ptr<T>& operator=(T& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (struct templates ArrayConstPolicy, AllocatorLH, ArrayDataBase and ArrayData, class template ArrayBase and ArrayLH:
    // the pop of the last element and the element access; the resize and the destruction of the dropped elements stay in the library)
    template <int MinCap, int Gran, bool NoShrink>
    struct ArrayConstPolicy
    {
        size_t Capacity;
    };

    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };

    template <int StatTag>
    struct AllocatorBaseLH
    {
    };

    template <class T>
    struct ConstructorMov
    {
        static void ConstructArray(T* p, size_t count)
        {
            for (size_t i = 0; i < count; ++i, ++p)
                new (p) T();
        }
    };

    template <class T, int StatTag>
    struct AllocatorLH : public AllocatorBaseLH<StatTag>, public ConstructorMov<T>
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

    template <class T, class AllocT, class PolicyT>
    struct ArrayData : public ArrayDataBase<T, AllocT, PolicyT>
    {
        typedef ArrayDataBase<T, AllocT, PolicyT> BaseType;

        void Resize(size_t newSize)
        {
            size_t oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template <class DataT>
    class ArrayBase
    {
    public:
        typedef typename DataT::ValueType ValueType;

        size_t GetSize() const { return Data.Size; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        void PopBack(size_t count = 1) { Data.Resize(Data.Size - count); }

        DataT Data;
    };

    template <class T, int StatTag, class PolicyT>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, StatTag>, PolicyT> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum BlendMode)
        enum BlendMode
        {
            Blend_None = 0,
            Blend_Normal = 1,
            Blend_Layer = 2,
            Blend_Multiply = 3,
            Blend_Screen = 4,
            Blend_Lighten = 5,
            Blend_Darken = 6,
            Blend_Difference = 7,
            Blend_Add = 8,
            Blend_Subtract = 9,
            Blend_Invert = 10,
            Blend_Alpha = 11,
            Blend_Erase = 12,
            Blend_Overlay = 13,
            Blend_HardLight = 14,
            Blend_Overwrite = 15,
            Blend_OverwriteAll = 16
        };

        // src: PDB 1.10.155 (class BlendState: only the test for the modes that need a target of their own is used here)
        struct BlendState
        {
            static bool IsTargetAllocationNeededForBlendMode(BlendMode mode);
        };

        // src: PDB 1.10.155 (enum RenderTargetUse)
        enum RenderTargetUse
        {
            RTUse_Unused = 0,
            RTUse_Unused_Cacheable = 2
        };

        // src: PDB 1.10.155 (class template Size)
        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(T w, T h) : Width(w), Height(h) {}
            Size(const Size<T>& sz) : Width(sz.Width), Height(sz.Height) {}
            template <class Other>
            Size(const Size<Other>& sz) : Width((T)sz.Width), Height((T)sz.Height) {}

            T Width;
            T Height;
        };

        typedef Size<unsigned long> ImageSize;

        // src: PDB 1.10.155 (class template RectData and Rect: the four edges; the float form carries the library's 16-byte alignment on its first member)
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

            Rect(const Size<T>& s)
            {
                x1 = 0;
                y1 = 0;
                x2 = s.Width;
                y2 = s.Height;
            }

            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }
        };
        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (class template Matrix2x4, written after the Scaleform GFx 4.3 source: the data sits in a base so the float form can be 16-byte aligned)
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

            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& src) { *this = src; }
            Matrix2x4& operator=(const Matrix2x4& src)
            {
                M[0][0] = src.M[0][0]; M[0][1] = src.M[0][1]; M[0][2] = src.M[0][2]; M[0][3] = src.M[0][3];
                M[1][0] = src.M[1][0]; M[1][1] = src.M[1][1]; M[1][2] = src.M[1][2]; M[1][3] = src.M[1][3];
                return *this;
            }

            void SetIdentity()
            {
                M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
                M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
            }

            Matrix2x4& AppendScaling(T sx, T sy)
            {
                M[0][0] *= sx;
                M[0][1] *= sx;
                M[0][2] *= sx;
                M[0][3] *= sx;
                M[1][0] *= sy;
                M[1][1] *= sy;
                M[1][2] *= sy;
                M[1][3] *= sy;
                return *this;
            }

            Matrix2x4& AppendTranslation(T dx, T dy)
            {
                M[0][3] += dx;
                M[1][3] += dy;
                return *this;
            }
        };

        // src: PDB 1.10.155 (the product of two matrices stays in the library)
        const Matrix2x4<float> operator*(const Matrix2x4<float>& m1, const Matrix2x4<float>& m2);

        // src: PDB 1.10.155 (class Color: the four 8-bit channels share the 32-bit value; the copy constructor is user-declared)
        class Color
        {
        public:
            Color() : Raw(0) {}
            Color(unsigned long c) : Raw(c) {}
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned long Raw;
        };

        // src: PDB 1.10.155 (class Cxform: two rows of four floats)
        class Cxform
        {
        public:
            float M[2][4];
        };

        // src: PDB 1.10.155 (class Texture)
        class Texture
        {
        public:
            unsigned char unknown000[0x38];
        };

        // src: PDB 1.10.155 (class RenderBuffer: a RefCountVImpl with the render target data pointer and the buffer size)
        class RenderBuffer : public RefCountVImpl
        {
        public:
            // src: PDB 1.10.155 (class RenderBuffer::RenderTargetData: a polymorphic record, the cache id at +0x18)
            class RenderTargetData
            {
            public:
                virtual ~RenderTargetData();

                unsigned char unknown008[0x10];
                unsigned __int64 CacheID;           // +0x18
            };

            RenderTargetData* GetRenderTargetData() const { return pRenderTargetData; }
            const ImageSize& GetBufferSize() const { return BufferSize; }

            unsigned char unknown010[0x10];
            RenderTargetData* pRenderTargetData;    // +0x20
            ImageSize BufferSize;                   // +0x28
        };

        // src: PDB 1.10.155 (class RenderTarget: a RenderBuffer with the view rectangle at +0x30; GetTexture and SetInUse are virtual slots 3 and 5)
        class RenderTarget : public RenderBuffer
        {
        public:
            virtual Texture* GetTexture() const;
            virtual int unknown020() const;
            virtual void SetInUse(RenderTargetUse use);

            const Rect<int>& GetRect() const { return ViewRect; }
            const ImageSize GetSize() const { return ImageSize(ViewRect.Width(), ViewRect.Height()); }

            Rect<int> ViewRect;                     // +0x30
        };

        // src: PDB 1.10.155 (class MatrixState: the user view matrix sits at +0x1e0)
        class MatrixState : public RefCountBase<MatrixState, 65>
        {
        public:
            virtual Matrix2x4<float>& GetFullViewportMatrix(const Size<int>& rtSize);

            unsigned char unknownField010[0x1d0];
            Matrix2x4<float> UserView;                          // +0x1e0
        };

        // src: PDB 1.10.155 (the matrix pool: handles to matrix data blocks; the element table has no name in the shared map)
        namespace MatrixPoolImpl
        {
            enum
            {
                Pool_DataUnitSize = 16
            };

            struct HMatrixConstants
            {
                enum ElementIndex
                {
                    Element_Cxform = 0,
                    Element_Matrix = 4
                };

                enum FormatBits
                {
                    Has_TableMask = 15
                };

                struct ElementsInfo
                {
                    unsigned char Offsets[5];
                };
            };

            extern const HMatrixConstants::ElementsInfo Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[16];

            // src: PDB 1.10.155 (class DataHeader: sits in memory before every matrix data set; the format byte is at +0xf)
            class DataHeader : public HMatrixConstants
            {
            public:
                unsigned char* GetDataStart() { return (unsigned char*)this + Pool_DataUnitSize; }
                void* GetData(ElementIndex index) { return GetDataStart() + GetElementInfo().Offsets[index] * Pool_DataUnitSize; }
                Matrix2x4<float>* GetMatrixPtr() { return (Matrix2x4<float>*)GetData(Element_Matrix); }
                const ElementsInfo& GetElementInfo() const { return Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & Has_TableMask]; }

                void* pHandle;                      // +0x0
                unsigned long RefCount;             // +0x8
                short DataPageOffset;               // +0xc
                unsigned char UnitSize;             // +0xe
                unsigned char Format;               // +0xf
            };

            // src: PDB 1.10.155 (struct EntryHandle: points to the data header)
            struct EntryHandle
            {
                Matrix2x4<float>* GetMatrixPtr() { return pHeader->GetMatrixPtr(); }

                DataHeader* pHeader;
            };

            // src: PDB 1.10.155 (class HMatrix: a handle to the matrix data)
            class HMatrix : public HMatrixConstants
            {
            public:
                const Matrix2x4<float>& GetMatrix2D() const { return *pHandle->GetMatrixPtr(); }

                EntryHandle* pHandle;
            };
        }

        // src: PDB 1.10.155 (class CacheablePrimitive: the cache state at +0x18, the two cached results, the area matrices)
        class RenderQueueItemInterface
        {
        public:
            virtual void unknown000() = 0;
        };

        class CacheablePrimitive : public RefCountBase<CacheablePrimitive, 67>, public RenderQueueItemInterface
        {
        public:
            enum CacheState
            {
                Cache_Uncached = 0,
                Cache_PreTarget = 1,
                Cache_Target = 2
            };

            const MatrixPoolImpl::HMatrix& GetAreaMatrix(unsigned index) const { return PrimitiveArea.Data.Data[index]; }
            void SetCacheResults(CacheState state, RenderTarget** presults, unsigned count);

            CacheState Caching;                                         // +0x18
            Ptr<RenderTarget> CacheResults[2];                          // +0x20
            ArrayLH<MatrixPoolImpl::HMatrix, 2, ArrayDefaultPolicy> PrimitiveArea;    // +0x30
            bool MaskPresent;                                           // +0x48
        };
        // The library's cached-results getter has no name in the shared map.
        void Scaleform_Render_CacheablePrimitive_GetCacheResults(CacheablePrimitive* self, RenderTarget** presults, unsigned count);

        // src: PDB 1.10.155 (class BlendPrimitive: the blend mode at +0x50)
        class BlendPrimitive : public CacheablePrimitive
        {
        public:
            BlendMode GetBlendMode() const { return BlendModeValue; }

            BlendMode BlendModeValue;                                   // +0x50
        };

        // src: PDB 1.10.155 (class ProfileViews: the profiler, the caching tests are the slots at +0x18 and +0x20)
        class ProfileViews
        {
        public:
            virtual ~ProfileViews();
            virtual void unknown008();
            virtual void unknown010();
            virtual bool IsFilterCachingEnabled() const;
            virtual bool IsBlendCachingEnabled() const;

            unsigned char unknown008x[0x28];
        };

        // src: PDB 1.10.155 (class RenderQueueProcessor: the emit filter at +0x30)
        class RenderQueueProcessor
        {
        public:
            enum QueueProcessFilter
            {
                QPF_All = 0,
                QPF_CacheableOnly = 1
            };

            void SetQueueEmitFilter(QueueProcessFilter filter) { QueueEmitFilter = filter; }

            unsigned char unknown000[0x30];
            QueueProcessFilter QueueEmitFilter;                         // +0x30
        };

        // src: PDB 1.10.155 (class template ShaderHAL: only the shader types of this renderer are named)
        namespace D3D1x
        {
            class ShaderManager;
            class ShaderInterface;
        }

        class HAL;
        // The library's state warning (HAL::checkState_EmitWarnings) has no name in the shared map.
        void Scaleform_Render_HAL_checkState_EmitWarnings(HAL* self, unsigned stateFlags, const char* funcName);

        // The library's function-local flag of the warn-once check in PopBlendMode has no name in the shared map.
        extern bool Scaleform_Render_ShaderHAL_warned_3;

        // src: PDB 1.10.155 (class HAL: the virtual slots are named by the library's names where used here, the others by their offset)
        class HAL : public RefCountBase<HAL, 65>
        {
        public:
            enum HALStateFlags
            {
                HS_InDisplay = 0x08,
                HS_InRenderTarget = 0x10,
                HS_InCachedFilter = 0x100,
                HS_InCachedBlend = 0x200,
                HS_InCachedTarget = HS_InCachedFilter | HS_InCachedBlend
            };

            enum PushRenderTargetFlags
            {
                PRT_NoClear = 1,
                PRT_Resolve = 2,
                PRT_NoSet = 4
            };

            // src: PDB 1.10.155 (struct HAL::BlendStackEntry: the blend primitive, the target it renders into and the layer alpha target)
            struct BlendStackEntry
            {
                Ptr<BlendPrimitive> pPrimitive;
                Ptr<RenderTarget> pRenderTarget;                        // +0x8
                Ptr<RenderTarget> pLayerAlpha;                          // +0x10
                bool LayerAlphaCleared;                                 // +0x18
                bool NoLayerParent;                                     // +0x19
            };

            // src: PDB 1.10.155 (struct HAL::RenderTargetEntry: the target, then the state that was current before it was pushed)
            struct RenderTargetEntry
            {
                Ptr<RenderTarget> pRenderTarget;
                unsigned char unknown008[0x308];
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
            virtual void PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = 0) = 0;
            virtual void PopRenderTarget(unsigned flags = 0) = 0;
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
            virtual void PopBlendMode() = 0;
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
            virtual void DrawableCopyback(Texture* source, const Matrix2x4<float>& mvp, const Matrix2x4<float>& texgen, unsigned colorMatrixMode) = 0;
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual RenderQueueProcessor& GetRQProcessor() = 0;
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();

            void applyBlendMode(BlendMode mode, bool sfmode, bool forceAc);
        protected:
            // src: PC_PDB_2019 0x142152b50 (function name, parameter names)
            bool checkState(unsigned stateFlags, const char* funcName)
            {
                if ((HALState & stateFlags) != stateFlags)
                {
                    Scaleform_Render_HAL_checkState_EmitWarnings(this, stateFlags, funcName);
                    return false;
                }
                return true;
            }

            BlendMode getLastBlendModeOrDefault() const;

        public:
            unsigned HALState;                          // +0x10
            unsigned char gap014[0x14];
            Ptr<MatrixState> Matrices;                  // +0x28
            ProfileViews Profiler;                      // +0x30
            unsigned char gap060[0x1e0];
            ArrayLH<BlendStackEntry, 2, ArrayConstPolicy<0, 8, true> > BlendModeStack;   // +0x240
            unsigned char gap258[0x20];
            ArrayLH<RenderTargetEntry, 2, ArrayConstPolicy<0, 8, true> > RenderTargetStack;   // +0x278
            unsigned char gap290[0x18];
            int CacheableIndex;                         // +0x2a8
            unsigned char gap2ac[0x84];
        };

        // src: PDB 1.10.155 (class template ShaderHAL: the shader state, the blend primitive draw at slot 0x2b0)
        template <class SManagerT, class SInterfaceT>
        class ShaderHAL : public HAL
        {
        public:
            virtual void PopBlendMode();

            virtual void unknown2a8();
            virtual void drawBlendPrimitive(BlendPrimitive* prim, Texture* blendSource, Texture* blendDest, Texture* blendAlpha);

            unsigned char unknown330[0x38358];
        };

        // src: PC_PDB_2019 0x14214dcb0 (function name, local names)
        template <>
        void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::PopBlendMode()
        {
            if (!checkState(HS_InDisplay, __FUNCTION__))
                return;

            BlendStackEntry e = BlendModeStack.Back();
            BlendModeStack.PopBack();

            // If doing a cached blend mode, and the level it will be displayed at has not been reached, ignore the pop.
            if ((HALState & HS_InCachedFilter) ||
                ((HALState & HS_InCachedTarget) && (CacheableIndex < (int)BlendModeStack.GetSize())))
                return;

            BlendMode nextBlendMode = getLastBlendModeOrDefault();
            bool wasCached = (HALState & HS_InCachedTarget) != 0;
            CacheableIndex = -1;

            BlendMode mode = e.pPrimitive->GetBlendMode();
            if (BlendState::IsTargetAllocationNeededForBlendMode(mode))
            {
                Ptr<RenderTarget> blendSource = 0;
                Ptr<RenderTarget> blendTarget = 0;
                Ptr<RenderTarget> blendAlpha = 0;

                if (!wasCached)
                {
                    blendSource = RenderTargetStack.Back().pRenderTarget;
                    blendAlpha = e.pLayerAlpha;
                    blendTarget = blendSource;

                    if (e.pRenderTarget == 0 || (mode == Blend_Layer && e.pLayerAlpha == 0))
                    {
                        applyBlendMode(nextBlendMode, false, (HALState & HS_InRenderTarget) != 0);
                        return;
                    }

                    bool unusedLayer = mode == Blend_Layer && !e.LayerAlphaCleared;

                    PopRenderTarget(unusedLayer ? 0 : PRT_NoSet);

                    if (!unusedLayer)
                    {
                        Ptr<RenderTarget> blendDest = RenderTargetStack.Back().pRenderTarget;
                        blendTarget = *CreateTempRenderTarget(blendSource->GetBufferSize(), false);

                        if (!blendTarget)
                        {
                            applyBlendMode(nextBlendMode, false, (HALState & HS_InRenderTarget) != 0);
                            return;
                        }
                        PushRenderTarget(RectF(blendTarget->GetSize()), blendTarget);

                        // Scaleform_Render_ShaderHAL_warned_3: the function-local flag of the warn-once check (src: PDB 1.10.155 local name warned; no map name).
                        if (!Scaleform_Render_ShaderHAL_warned_3)
                            Scaleform_Render_ShaderHAL_warned_3 = (mode != Blend_Layer && (!blendDest || !blendDest->GetTexture()));

                        if ((blendDest && blendDest->GetTexture()) ||
                            (blendAlpha && blendAlpha->GetTexture()))
                        {
                            applyBlendMode(Blend_OverwriteAll, false, true);
                            drawBlendPrimitive(e.pPrimitive,
                                blendSource->GetTexture(),
                                mode == Blend_Layer ? 0 : blendDest->GetTexture(),
                                blendAlpha ? blendAlpha->GetTexture() : 0);
                        }
                        PopRenderTarget();
                    }
                }
                else
                {
                    RenderTarget* cacheResults[2];
                    Scaleform_Render_CacheablePrimitive_GetCacheResults(e.pPrimitive, cacheResults, 2);
                    blendTarget = cacheResults[0];
                    blendAlpha = cacheResults[1];
                }

                Matrix2x4<float> mvp = Matrices->UserView * e.pPrimitive->GetAreaMatrix(0).GetMatrix2D();
                const Rect<int>& srect = blendTarget->GetRect();
                Matrix2x4<float> texgen;
                texgen.AppendTranslation((float)srect.x1, (float)srect.y1);
                texgen.AppendScaling((float)srect.Width() / blendTarget->GetBufferSize().Width, (float)srect.Height() / blendTarget->GetBufferSize().Height);

                applyBlendMode(mode == Blend_Layer ? Blend_Layer : Blend_OverwriteAll, true, (HALState & HS_InRenderTarget) != 0);
                DrawableCopyback(blendTarget->GetTexture(), mvp, texgen, 0);

                if (!wasCached)
                {
                    RenderBuffer::RenderTargetData* prt = blendTarget->GetRenderTargetData();
                    if (Profiler.IsBlendCachingEnabled())
                    {
                        RenderTarget* cacheResults[1] = { blendTarget };
                        e.pPrimitive->SetCacheResults(CacheablePrimitive::Cache_Target, cacheResults, 1);
                        prt->CacheID = reinterpret_cast<unsigned __int64>(e.pPrimitive.GetPtr());
                    }
                }
                else if (!Profiler.IsBlendCachingEnabled())
                {
                    e.pPrimitive->SetCacheResults(CacheablePrimitive::Cache_Uncached, 0, 0);
                }

                if (blendSource)
                    blendSource->SetInUse(RTUse_Unused);
                if (blendAlpha)
                    blendAlpha->SetInUse(RTUse_Unused);

                blendTarget->SetInUse(RTUse_Unused_Cacheable);
            }
            else if (mode == Blend_Alpha || mode == Blend_Erase)
            {
                if (!e.NoLayerParent)
                    PopRenderTarget();
                else
                    nextBlendMode = Blend_Normal;
            }

            if (wasCached)
            {
                GetRQProcessor().SetQueueEmitFilter(RenderQueueProcessor::QPF_All);
                HALState &= ~HS_InCachedTarget;
            }

            applyBlendMode(nextBlendMode, false, (HALState & HS_InRenderTarget) != 0);
        }
    }
}
