// Functions of Scaleform/render/Render_ShapeDataFloatMP in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1423ff900  Scaleform/render/Render_ShapeDataFloatMP.cpp:23
#pragma push_macro("SF_NOVTABLE")
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Render::MeshProvider_KeySupport vftables (RefCountBase part, MeshProvider part)
extern const void* const Scaleform_Render_MeshProvider_KeySupport_vftable_RefCountBase[];
extern const void* const Scaleform_Render_MeshProvider_KeySupport_vftable[];
// Render::ShapeDataFloatMP vftables (RefCountBase part, MeshProvider part)
extern const void* const Scaleform_Render_ShapeDataFloatMP_vftable_RefCountBase[];
extern const void* const Scaleform_Render_ShapeDataFloatMP_vftable_MeshProvider[];
// Render::ShapeDataFloat vftable
extern const void* const Scaleform_Render_ShapeDataFloat_vftable[];
// Render::ShapeDataFloatTempl<ArrayLH_POD<UByte> > vftable (its store is dead here)
extern const void* const Scaleform_Render_ShapeDataFloatTempl_vftable[];
// Render::ShapeMeshProvider vftables (RefCountBase part, MeshProvider part)
extern const void* const Scaleform_Render_ShapeMeshProvider_vftable_RefCountBase[];
extern const void* const Scaleform_Render_ShapeMeshProvider_vftable_MeshProvider[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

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
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo& info);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }

        C* pObject;
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        AtomicPtr() { this->Value = 0; }
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH_POD
    {
    public:
        ArrayLH_POD() : Data(0), Size(0) {}
        // stand-in: an empty copy, so the ShapeMeshProvider ctor can store its vftables before DrawLayers
        ArrayLH_POD(const ArrayLH_POD&) : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    namespace Render
    {
        class MeshKeySet;

        template <class T>
        class Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}

            T x1, y1, x2, y2;
        };

        class SF_NOVTABLE MeshProvider
        {
        public:
            virtual ~MeshProvider();
        };

        class MeshProvider_KeySupport;
    }

    // The MeshProvider_KeySupport vftables (no symbol-map names) are stored by hand right after the
    // refcount base is built, where the compiler would store the real ones.
    template <>
    inline RefCountBase<Render::MeshProvider_KeySupport, 71>::RefCountBase();

    namespace Render
    {
        class SF_NOVTABLE MeshProvider_KeySupport : public RefCountBase<MeshProvider_KeySupport, 71>, public MeshProvider
        {
        public:
            MeshProvider_KeySupport() : pDelegate(0) {}

            AtomicPtr<MeshKeySet> hKeySet;
            void* pDelegate;
        };
    }

    template <>
    inline RefCountBase<Render::MeshProvider_KeySupport, 71>::RefCountBase()
    {
        Render::MeshProvider_KeySupport* self = static_cast<Render::MeshProvider_KeySupport*>(this);
        *reinterpret_cast<const void* const**>(static_cast<RefCountBase<Render::MeshProvider_KeySupport, 71>*>(self)) = Scaleform_Render_MeshProvider_KeySupport_vftable_RefCountBase;
        *reinterpret_cast<const void* const**>(static_cast<Render::MeshProvider*>(self)) = Scaleform_Render_MeshProvider_KeySupport_vftable;
    }

    namespace Render
    {
        class ShapeDataInterface : public RefCountVImpl
        {
        };

        struct FillStyleType;
        struct StrokeStyleType;

        template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
        class ArrayLHS
        {
        public:
            ArrayLHS() : Data(0), Size(0) {}

            T* Data;
            UPInt Size;
            SizePolicy Policy;
        };

        // The game's ShapeDataFloatTempl vftable (Scaleform_Render_ShapeDataFloatTempl_vftable) has no symbol-map name,
        // so its ctor stores it by hand.
        template <class ContainerType>
        class SF_NOVTABLE ShapeDataFloatTempl : public ShapeDataInterface
        {
        public:
            enum DataStatus
            {
                Status_Clear
            };

            ShapeDataFloatTempl(ContainerType* data)
                : Status((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_ShapeDataFloatTempl_vftable, Status_Clear)), Data(data), StartingPos(0), StartX(0), StartY(0), LastX(0), LastY(0) {}

            DataStatus Status;
            ArrayLHS<FillStyleType, 2, ArrayDefaultPolicy> Fills;
            ArrayLHS<StrokeStyleType, 2, ArrayDefaultPolicy> Strokes;
            ContainerType* Data;
            unsigned StartingPos;
            float StartX;
            float StartY;
            float LastX;
            float LastY;
        };

        class MorphShapeData : public RefCountVImpl
        {
        public:
            MorphShapeData(ShapeDataInterface* shape);

            static void* operator new(UPInt size, const void* paddr) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(paddr, size, AllocInfo(71)); }
            static void operator delete(void* p, const void* paddr);

            Ptr<ShapeDataInterface> pMorphTo;
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Container1;
            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Container2;
            ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > ShapeData1;
            ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> > ShapeData2;
        };

        // The game's ShapeMeshProvider vftables (Scaleform_Render_ShapeMeshProvider_vftable_RefCountBase / Scaleform_Render_ShapeMeshProvider_vftable_MeshProvider) have no symbol-map
        // names, so the ctor stores them by hand.
        class SF_NOVTABLE ShapeMeshProvider : public MeshProvider_KeySupport
        {
        public:
            struct DrawLayerType;

            ShapeMeshProvider(ShapeDataInterface* shape, ShapeDataInterface* shapeMorph);
            ShapeMeshProvider() : pShapeData(0)
            {
                *reinterpret_cast<const void* const**>(static_cast<RefCountBase<MeshProvider_KeySupport, 71>*>(this)) = Scaleform_Render_ShapeMeshProvider_vftable_RefCountBase;
                *reinterpret_cast<const void* const**>(static_cast<MeshProvider*>(this)) = Scaleform_Render_ShapeMeshProvider_vftable_MeshProvider;
            }

        private:
            void createMorphData();
            void acquireShapeData();

        public:
            ArrayLH_POD<DrawLayerType, 2, ArrayDefaultPolicy> DrawLayers;
            ArrayLH_POD<unsigned int, 2, ArrayDefaultPolicy> FillToStyleTable;
            Ptr<ShapeDataInterface> pShapeData;
            Ptr<MorphShapeData> pMorphData;
            void* unk68;
            Rect<float> IdentityBounds;
            bool GradientMorph;
            bool Strokes;
        };

        // The game's ShapeDataFloat vftable (Scaleform_Render_ShapeDataFloat_vftable) has no symbol-map name, so its ctor stores it by hand.
        class SF_NOVTABLE ShapeDataFloat : public ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >
        {
        public:
            ShapeDataFloat()
                : ShapeDataFloatTempl<ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> >(&Container),
                  Container((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_ShapeDataFloat_vftable, ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy>()))
            {
            }

            static void* operator new(UPInt size, const void* paddr) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(paddr, size, AllocInfo(71)); }
            static void operator delete(void* p, const void* paddr);

            ArrayLH_POD<unsigned char, 2, ArrayDefaultPolicy> Container;
        };

        // The game's ShapeDataFloatMP vftables (Scaleform_Render_ShapeDataFloatMP_vftable_RefCountBase / Scaleform_Render_ShapeDataFloatMP_vftable_MeshProvider) have no symbol-map
        // names, so the ctor stores them by hand.
        class SF_NOVTABLE ShapeDataFloatMP : public ShapeMeshProvider
        {
        public:
            ShapeDataFloatMP();

            Ptr<ShapeDataFloat> pData;
        };

        // src: PC_PDB_2019 0x1423ff900
        ShapeDataFloatMP::ShapeDataFloatMP()
            : pData((*reinterpret_cast<const void* const**>(static_cast<RefCountBase<MeshProvider_KeySupport, 71>*>(this)) = Scaleform_Render_ShapeDataFloatMP_vftable_RefCountBase,
                     *reinterpret_cast<const void* const**>(static_cast<MeshProvider*>(this)) = Scaleform_Render_ShapeDataFloatMP_vftable_MeshProvider, (ShapeDataFloat*)0))
        {
            pData = *new (this) ShapeDataFloat();
        }
    }
}
#pragma pop_macro("SF_NOVTABLE")
