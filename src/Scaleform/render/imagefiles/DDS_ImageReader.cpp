// Functions of Scaleform/render/imagefiles/DDS_ImageReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1424204e0  Scaleform/render/imagefiles/Render_ImageFileUtil.h:142
// Scaleform_Render_FileHeaderReader_4_ctor: initialises the object through the shared initialiser, handing it the
// member at +8 and the kind 4.

struct SharedInitTarget
{
    SharedInitTarget* Scaleform_Render_FileHeaderReader_4_ctor(void* a_arg1, void* a_arg2, void* a_arg3);
    void Scaleform_Render_FileHeaderReaderImpl_ctor(void* a_arg1, void* a_arg2, void* a_arg3, void* a_member, unsigned char a_kind);

    void* unk00;
    void* member;
};

SharedInitTarget* SharedInitTarget::Scaleform_Render_FileHeaderReader_4_ctor(void* a_arg1, void* a_arg2, void* a_arg3)
{
    Scaleform_Render_FileHeaderReaderImpl_ctor(a_arg1, a_arg2, a_arg3, &member, 4);
    return this;
}

// @f4 0x142420550  Scaleform/render/imagefiles/DDS_ImageReader.cpp:163
namespace ns_Scaleform_Render_DDS_DDSFileImageSource_ctor {
extern uint8_t Scaleform_Render_DDS_DDSFileImageSource_vftable;

struct DDSHeaderInfo {
    uint8_t storage[8];
    DDSHeaderInfo& operator=(uint64_t value) {
        *reinterpret_cast<uint64_t*>(storage) = value;
        return *this;
    }
};

struct DDSFileImageSource {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flag38;
    uint8_t unk39;
    uint8_t unk3a;
    uint8_t unk3b;
    DDSHeaderInfo field3c;
    DDSHeaderInfo field44;
    DDSHeaderInfo field4c;
    DDSHeaderInfo field54;
    DDSHeaderInfo field5c;
    uint8_t field64;
    uint8_t field65;
    uint8_t field66;
    uint8_t field67;
    uint8_t field68;
    uint8_t unk69;
    uint8_t unk6a;
    uint8_t unk6b;
    uint8_t field6c;
};

void Scaleform_Render_FileImageSource_ctor(DDSFileImageSource* object, void* arg1, void* arg2, uint32_t arg3);

DDSFileImageSource* Scaleform_Render_DDS_DDSFileImageSource_ctor(DDSFileImageSource* object, void* file, void* format)
{
    Scaleform_Render_FileImageSource_ctor(object, file, format, 0);
    object->flag38 = 0;
    object->vtable = &Scaleform_Render_DDS_DDSFileImageSource_vftable;
    object->field4c = 1;
    object->field3c = 0;
    object->field44 = 0;
    object->field5c = 0;
    object->field54 = 0;
    uint8_t value = object->field68;
    object->field64 = 0;
    object->field67 = value;
    object->field66 = value;
    object->field65 = value;
    (&object->field6c)[0] = 0;
    return object;
}
}   // namespace ns_Scaleform_Render_DDS_DDSFileImageSource_ctor

// @f4 0x142420650
namespace ns_Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_DDS {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_Render_ImageFileHandler_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_DDS(UnkObject *object, unsigned char flags)
{
    object->vftable = &Scaleform_Render_ImageFileHandler_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_DDS

// @f4 0x142420680
namespace ns_Scaleform_Render_DDS_DDSFileImageSource_scalar_deleting_dtor {
extern "C" void Scaleform_Render_FileImageSource_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void* Scaleform_Render_DDS_DDSFileImageSource_vftable;

struct DDSFileImageSource {
    void* vtable;
};

extern "C" DDSFileImageSource* Scaleform_Render_DDS_DDSFileImageSource_scalar_deleting_dtor(DDSFileImageSource* self, uint32_t flags)
{
    self->vtable = &Scaleform_Render_DDS_DDSFileImageSource_vftable;
    Scaleform_Render_FileImageSource_dtor(self);
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vt = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFn)(void*, void*);
        FreeFn fn = reinterpret_cast<FreeFn>(vt[0x60 / 8]);
        fn(mgr, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_DDS_DDSFileImageSource_scalar_deleting_dtor

// @f4 0x1424206d0
namespace ns_Scaleform_Render_DDS_FileReader_scalar_deleting_dtor {
extern void* Scaleform_Render_ImageFileHandler_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_DDS_FileReader_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_ImageFileHandler_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_DDS_FileReader_scalar_deleting_dtor

// @f4 0x142420750  Scaleform/render/imagefiles/DDS_ImageReader.cpp:121
struct BitWidths {
    uint32_t unk00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint8_t unk14;
    uint8_t width15;
    uint8_t width16;
    uint8_t width17;
    uint8_t width18;
};

static inline uint32_t bit_width(uint32_t value)
{
    uint32_t shift = 0;
    if (value != 0)
    {
        if ((value & 0xffffff) == 0)
        {
            value >>= 24;
            shift = 24;
        }
        else if ((value & 0xffff) == 0)
        {
            value >>= 16;
            shift = 16;
        }
        else if ((value & 0xff) == 0)
        {
            value >>= 8;
            shift = 8;
        }
        while ((value & 1) == 0)
        {
            value >>= 1;
            ++shift;
        }
    }
    return shift;
}

void Scaleform_Render_DDS_DDSDescr_CalcShifts(BitWidths* self)
{
    self->width15 = (uint8_t)bit_width(self->field04);
    self->width16 = (uint8_t)bit_width(self->field08);
    self->width17 = (uint8_t)bit_width(self->field0c);
    self->width18 = (uint8_t)bit_width(self->field10);
}

// @f4 0x142420ae0  Scaleform/render/imagefiles/dds_imagefile.h:33
// Returns the fixed value 0x3; what the value means is not known yet.
int Scaleform_Render_DDS_FileReader_GetFormat()
{
    return 0x3;
}

// @f4 0x142420af0  Scaleform/render/imagefiles/DDS_ImageReader.cpp:168
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
};
int Scaleform_Render_DDS_DDSFileImageSource_GetMipmapCount(const Record* record)
{
    return record->unk4c;
}

// @f4 0x142420b00  Scaleform/render/imagefiles/DDS_ImageReader.cpp:183
namespace ns_Scaleform_Render_DDS_Image_ParseDDSHeader {
namespace Scaleform { namespace Render { namespace DDS {

struct ImageInfo {
    unsigned width;
    unsigned height;
    unsigned pitch;
    unsigned format;
    unsigned mipCount;
    unsigned bitCount;
    unsigned maskR;
    unsigned maskG;
    unsigned maskB;
    unsigned maskA;
    bool hasAlphaMask;
};

// src: PC_PDB_2019 0x142420b00
bool Image_ParseDDSHeader(ImageInfo* pinfo, const unsigned* buf, const void** pdata)
{
    const unsigned* cur = buf;
    unsigned flags = *buf++;
    unsigned height = *buf++;
    if (flags & 2)
        pinfo->height = height;
    unsigned width = *buf++;
    if (flags & 4)
        pinfo->width = width;
    unsigned pitch = *buf++;
    unsigned hasPitch = flags & 8;
    if (hasPitch)
        pinfo->pitch = pitch;
    else if (flags & 0x80000)
        pinfo->pitch = (pitch / pinfo->height) * 4;
    cur += 5;
    unsigned mips = *cur++;
    if (flags & 0x20000)
        pinfo->mipCount = mips;
    if (flags & 0x1000) {
        cur += 11;
        unsigned pfSize = *cur++;
        if (pfSize != 32)
            return false;
        unsigned pfFlags = *cur++;
        unsigned fourCC = *cur++;
        if (pfFlags & 4) {
            if (fourCC == 0x35545844)
                pinfo->format = 0x34;
            else if (fourCC == 0x33545844)
                pinfo->format = 0x33;
            else if (fourCC == 0x31545844)
                pinfo->format = 0x32;
            else if ((fourCC - 0x32545844 & 0xFDFFFFFF) == 0)
                return false;
            else if (fourCC == 0x30315844)
                pinfo->format = 0x35;
            else
                return false;
            cur += 5;
        } else if ((pfFlags & 0x40) || (pfFlags & 2)) {
            unsigned bits = *cur++;
            pinfo->bitCount = bits;
            switch (bits) {
            case 8:
                if (!(pfFlags & 2))
                    return false;
                pinfo->format = 9;
                break;
            case 24:
                pinfo->format = 3;
                break;
            case 32:
                pinfo->format = 1;
                break;
            default:
                return false;
            }
            if (!hasPitch)
                pinfo->pitch = (bits >> 3) * pinfo->width;
            pinfo->maskR = *cur++;
            pinfo->maskG = *cur++;
            pinfo->maskB = *cur++;
            unsigned a = *cur++;
            if (pfFlags & 1) {
                pinfo->maskA = a;
                pinfo->hasAlphaMask = true;
            }
        }
        if (pinfo->format == 0)
            return false;
    } else {
        cur += 19;
    }
    if (pdata)
        *pdata = cur + 5;
    return true;
}

}}}
}   // namespace ns_Scaleform_Render_DDS_Image_ParseDDSHeader

// @f4 0x142420d20  Scaleform/render/imagefiles/DDS_ImageReader.cpp:328
struct Shifts {
    uint8_t unk00[0x14];
    uint8_t hasAlpha;
    uint8_t s15;
    uint8_t s16;
    uint8_t s17;
    uint8_t s18;
};

bool Scaleform_Render_DDS_ProcessUDDSData(uint8_t* buf, size_t size, uint32_t mode, const Shifts* sh) {
    if (mode == 3) {
        for (uint32_t i = 0; (size_t)i < size; i += 3) {
            uint32_t v = ((uint32_t)buf[i + 2] << 16) | ((uint32_t)buf[i + 1] << 8) | buf[i];
            buf[i + 2] = (uint8_t)(v >> sh->s17);
            buf[i + 1] = (uint8_t)(v >> sh->s16);
            buf[i] = (uint8_t)(v >> sh->s15);
        }
    } else if (mode == 1) {
        for (uint32_t i = 0; (size_t)i < size; i += 4) {
            uint32_t v = ((uint32_t)buf[i + 3] << 24) | ((uint32_t)buf[i + 2] << 16) | ((uint32_t)buf[i + 1] << 8) | buf[i];
            buf[i + 2] = (uint8_t)(v >> sh->s17);
            buf[i + 1] = (uint8_t)(v >> sh->s16);
            buf[i] = (uint8_t)(v >> sh->s15);
            if (sh->hasAlpha) {
                buf[i + 3] = (uint8_t)(v >> sh->s18);
            } else {
                buf[i + 3] = 0xFF;
            }
        }
    }
    return true;
}

// @f4 0x142420f90  Scaleform/render/imagefiles/DDS_ImageReader.cpp:446
namespace ns_Scaleform_Render_DDS_FileReader_ReadImageSource {
namespace Scaleform
{

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* Alloc(size_t size, const void* info); // +0x50
};

class File
{
public:
    virtual void v0();
    virtual void v1();
    virtual bool IsValid(); // +0x10
};

namespace Render
{

enum ImageFormat
{
    Image_None = 0
};

class TextureManager;
class ImageUpdateSync;

struct ImageCreateArgs
{
    unsigned int Use;
    MemoryHeap* pHeap;
    TextureManager* pManager;
    ImageUpdateSync* pUpdateSync;
    ImageFormat Format;
};

class ImageSource
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Release(); // +0x10
};

namespace DDS
{

class DDSFileImageSource : public ImageSource
{
public:
    bool ReadHeader();
};

class FileReader
{
public:
    virtual ImageSource* ReadImageSource(File* file, ImageCreateArgs const& args) const;
};

} // namespace DDS
} // namespace Render
} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

Scaleform::Render::DDS::DDSFileImageSource* Scaleform_Render_DDS_DDSFileImageSource_ctor(
    void* mem,
    Scaleform::File* file,
    Scaleform::Render::ImageFormat format);

// src: PC_PDB_2019 0x142420f90
Scaleform::Render::ImageSource* Scaleform::Render::DDS::FileReader::ReadImageSource(
    Scaleform::File* file,
    Scaleform::Render::ImageCreateArgs const& args) const
{
    if (!file || !file->IsValid())
    {
        return 0;
    }

    void* mem = Scaleform_Memory_pGlobalHeap->Alloc(0x70, 0);
    DDSFileImageSource* source = mem ? Scaleform_Render_DDS_DDSFileImageSource_ctor(mem, file, args.Format) : 0;
    if (source && !source->ReadHeader())
    {
        source->Release();
        return 0;
    }
    return source;
}
}   // namespace ns_Scaleform_Render_DDS_FileReader_ReadImageSource

// @f4 0x142b37e10  Scaleform/render/imagefiles/DDS_ImageReader.cpp:461
namespace ns_init_Scaleform_Render_DDS_FileReader_Instance {
void atexit_Scaleform_Render_DDS_FileReader_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_DDS_FileReader_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_DDS_FileReader_Instance);
}
}   // namespace ns_init_Scaleform_Render_DDS_FileReader_Instance

// @f4 0x142c01ba0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_ImageFileHandler_vftable;
extern void* Scaleform_Render_DDS_FileReader_Instance;

void atexit_Scaleform_Render_DDS_FileReader_Instance()
{
    Scaleform_Render_DDS_FileReader_Instance = &Scaleform_Render_ImageFileHandler_vftable;
}
