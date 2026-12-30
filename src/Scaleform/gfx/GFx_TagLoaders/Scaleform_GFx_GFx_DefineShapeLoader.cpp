#include "f4_common.h"

// Scaleform::GFx::Resource vftable
extern const void* const Scaleform_GFx_Resource_vftable[];
// Scaleform::GFx::ConstShapeWithStyles vftable
extern const void* const Scaleform_GFx_ConstShapeWithStyles_vftable[];
// ShapeLoader id log format string
extern const char str_ShapeLoader_id_d[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        virtual void* Alloc(UPInt size, unsigned flags);
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        AtomicValueBase() {}

        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        AtomicInt() {}
    };

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        ArrayDefaultPolicy Policy;
    };

    namespace Render
    {
        template <class T>
        struct RectData
        {
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect() { SetRect(0, 0, 0, 0); }
            void SetRect(T l, T t, T r, T b)
            {
                this->x1 = l;
                this->y1 = t;
                this->x2 = r;
                this->y2 = b;
            }
            Rect(T l, T t, T r, T b)
            {
                this->x1 = l;
                this->y1 = t;
                this->x2 = r;
                this->y2 = b;
            }
        };

        template <class T>
        class Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }
            void SetIdentity()
            {
                M[0][0] = 1;
                M[0][1] = 0;
                M[0][2] = 0;
                M[0][3] = 0;
                M[1][0] = 0;
                M[1][1] = 1;
                M[1][2] = 0;
                M[1][3] = 0;
            }

            T M[2][4];
        };
    }

    namespace GFx
    {
        class ResourceLib;
        class LoadProcess;
        class MovieBindProcess;

        enum TagType
        {
            Tag_End
        };

        struct TagInfo
        {
            TagType TagType;
            int TagOffset;
            int TagLength;
            int TagDataOffset;
        };

        template <class Derived>
        class LogBase
        {
        public:
            virtual ~LogBase();

            void LogParse(const char* pfmt, ...) const;
        };

        class Stream : public LogBase<Stream>
        {
        public:
            void Align() { UnusedBits = 0; }
            int Tell() const { return (int)(FilePos - DataSize + Pos); }
            unsigned short ReadU16()
            {
                Align();
                if ((int)(DataSize - Pos) < 2)
                    PopulateBuffer(2);
                unsigned short val = (unsigned short)(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
                Pos += 2;
                return val;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            void* pLog;
            void* pParseControl;
            unsigned ParseFlags;
            void* pInput;
            unsigned char CurrentByte;
            unsigned char UnusedBits;
            void* FileName[2];
            int TagStack[2];
            unsigned TagStackEntryCount;
            unsigned Pos;
            unsigned DataSize;
            unsigned FilePos;
            bool ResyncFile;
            unsigned char* pBuffer;
            unsigned BufferSize;
            unsigned char BuiltinBuffer[512];
        };

        class ResourceId
        {
        public:
            enum
            {
                InvalidId = 1 << 18
            };

            ResourceId(unsigned id) : Id(id) {}
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned Id;
        };

        // Stand-in without virtuals: the game's Resource vftable (Scaleform_GFx_Resource_vftable) has no
        // symbol-map name, so the ctor stores it by hand.
        class Resource
        {
        public:
            Resource() : vfptr(Scaleform_GFx_Resource_vftable)
            {
                RefCount.Value = 1;
                pLib = 0;
            }

            void Release();

            const void* const* vfptr;
            AtomicInt<int> RefCount;
            ResourceLib* pLib;
        };

        class CharacterDef : public Resource
        {
        public:
            CharacterDef() : Id(ResourceId::InvalidId) {}

            ResourceId Id;
        };

        class ShapeDataInterface : public RefCountVImpl
        {
        public:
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
            virtual void vf70();
            virtual void Read(LoadProcess* p, TagType tagType, unsigned lenInBytes, bool withStyle);
        };

        class ShapeDataBase : public ShapeDataInterface
        {
        public:
            ShapeDataBase() : Paths(0), Flags(0) {}

            const unsigned char* Paths;
            unsigned char Flags;
        };

        // The game's ConstShapeWithStyles vftable (Scaleform_GFx_ConstShapeWithStyles_vftable) has no symbol-map name,
        // so the ctor stores it by hand.
        class __declspec(novtable) ConstShapeWithStyles : public ShapeDataBase
        {
        public:
            ConstShapeWithStyles() : Styles(0), FillStylesNum(0), StrokeStylesNum(0), Bound((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_ConstShapeWithStyles_vftable, 0.0f), 0, 0, 0) {}

            void* operator new(UPInt size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
            void operator delete(void* p, MemoryHeap* heap);

            unsigned char* Styles;
            unsigned FillStylesNum;
            unsigned StrokeStylesNum;
            Render::Rect<float> Bound;
            Render::Rect<float> RectBound;
        };

        class ShapeCharacterDefBase : public Resource
        {
        public:
            ResourceId Id;
        };

        // stand-in: the shape character def is only reached through its vftable here
        class SwfShapeCharacterDef
        {
        public:
            SwfShapeCharacterDef(ShapeDataBase* pshape);

            void* operator new(UPInt size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
            void operator delete(void* p, MemoryHeap* heap);

            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void vf30();
            virtual Render::Rect<float> GetBound(float morphRatio = 0) const;

            // the def is a Resource underneath (its vftable is reached directly here)
            void Release() { reinterpret_cast<Resource*>(this)->Release(); }

            int RefCount;
            ResourceLib* pLib;
            ResourceId Id;
            void* unk20;
            Ptr<ShapeDataBase> pShape;
        };

        class MovieDataDef
        {
        public:
            class LoadTaskData
            {
            public:
                void AddResource(ResourceId rid, Resource* pres);

                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                MemoryHeap* pHeap;
            };
        };

        struct SWFProcessInfo
        {
            Stream Stream;
            // stand-in for the rest of SWFProcessInfo (PDB: 784 bytes in all)
            UPInt unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
            UPInt unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308;
        };

        class LoaderTask
        {
        public:
            virtual ~LoaderTask();

            int RefCount;
            int ThisTaskId;
            int CurrentState;
            void* pLoadStates;
        };

        class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
        {
        public:
            enum LoadStateType
            {
                LS_LoadingRoot
            };

            Stream* GetStream() { return pAltStream ? pAltStream : &ProcessInfo.Stream; }
            unsigned short ReadU16() { return GetStream()->ReadU16(); }
            MemoryHeap* GetLoadHeap() const { return pLoadData->pHeap; }
            void AddResource(ResourceId rid, Resource* pres)
            {
                if (LoadState == LS_LoadingRoot)
                    pLoadData->AddResource(rid, pres);
            }
            int Tell() { return GetStream()->Tell(); }

            unsigned ParseFlags;
            MovieBindProcess* pBindProcess;
            MovieDataDef::LoadTaskData* pLoadData;
            MovieDataDef* pDataDef_Unsafe;
            void* unk48;
            SWFProcessInfo ProcessInfo;
            void* pJpegTables;
            unsigned LoadFlags;
            unsigned ImportIndex;
            void* pTempBindData;
            unsigned ImportDataCount;
            unsigned ResourceDataCount;
            unsigned FontDataCount;
            void* pImportDataLast;
            void* pImportData;
            void* pResourceData;
            void* pResourceDataLast;
            void* pFontData;
            void* pFontDataLast;
            LoadStateType LoadState;
            void* pTimelineDef;
            ArrayLH<void*> FrameTags[2];
            ArrayLH<void*> InitActionTags;
            unsigned ASInitActionTagsNum;
            Stream* pAltStream;
        };

        // src: PC_PDB_2019 0x1421300d0
        void GFx_DefineShapeLoader(LoadProcess* p, const TagInfo& tagInfo)
        {
            unsigned short characterId = p->ReadU16();
            p->LogParse("  ShapeLoader: id = %d\n", characterId);
            Ptr<ConstShapeWithStyles> pshape = *new (p->GetLoadHeap()) ConstShapeWithStyles();
            pshape->Read(p, tagInfo.TagType, tagInfo.TagLength + tagInfo.TagDataOffset - p->Tell(), true);
            Ptr<SwfShapeCharacterDef> pdef = *new (p->GetLoadHeap()) SwfShapeCharacterDef(pshape);
            p->LogParse("  bound rect:");
            __declspec(align(16)) Render::Rect<float> r = pdef->GetBound();

            p->AddResource(ResourceId(characterId), (Resource*)(SwfShapeCharacterDef*)pdef);
        }
    }
}
