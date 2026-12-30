// Functions of Scaleform/render/imagefiles/SIF_ImageReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142422910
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
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* Scaleform_Render_SIF_SIFFileImageSource_vftable;

namespace Scaleform
{
    namespace Render
    {
        class Palette
        {
        public:
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            volatile long RefCount;
        };

        template <class C>
        class Ptr
        {
        public:
            ~Ptr()
            {
                if (pObject)
                    pObject->Release();
            }

            C* pObject;
        };

        class ImageData
        {
        public:
            ~ImageData() { freePlanes(); }

        private:
            void freePlanes();

        public:
            void* unk00[3];
            Ptr<Palette> pPalette;
            void* unk20[2];
        };

        class FileImageSource
        {
        public:
            virtual ~FileImageSource();

            void* unk08[6];
        };

        namespace SIF
        {
            class SIFFileImageSource : public FileImageSource
            {
            public:
                void* Scaleform_Render_SIF_SIFFileImageSource_scalar_deleting_dtor(unsigned flags);

                ImageData Data;
            };

            // src: PC_PDB_2019 0x142422910 (SIFFileImageSource scalar deleting dtor)
            void* SIFFileImageSource::Scaleform_Render_SIF_SIFFileImageSource_scalar_deleting_dtor(unsigned flags)
            {
                *(void**)this = &Scaleform_Render_SIF_SIFFileImageSource_vftable;
                Data.~ImageData();
                this->FileImageSource::~FileImageSource();
                if (flags & 1)
                    Scaleform_Memory_pGlobalHeap->Free(this);
                return this;
            }
        }
    }
}
