// Functions of Scaleform/gfx/GFx_ImageSupport in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "shared/Member40_Object.h"
#include "shared/ObjectSlot.h"

// @f4 0x142301c10  Scaleform/render/imagefiles/Render_ImageFileUtil.h:210
namespace ns_Scaleform_Render_ImageScanlineBuffer_4096_ctor {
struct Object;

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void Scaleform_Render_ImageScanlineBufferImpl_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* Scaleform_Render_ImageScanlineBuffer_4096_ctor(Object* apThis, unsigned __int64 readFormat, unsigned __int64 width, unsigned __int64 convertSourceFormat)
{
	Scaleform_Render_ImageScanlineBufferImpl_ctor(apThis, readFormat, width, convertSourceFormat, &apThis->k40, 0x1000);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ImageScanlineBuffer_4096_ctor

// @f4 0x142301c40  Scaleform/render/imagefiles/Render_ImageFileUtil.h:210
namespace ns_Scaleform_Render_ImageScanlineBuffer_768_ctor {
struct Object;

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void Scaleform_Render_ImageScanlineBufferImpl_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* Scaleform_Render_ImageScanlineBuffer_768_ctor(Object* apThis, unsigned __int64 readFormat, unsigned __int64 width, unsigned __int64 convertSourceFormat)
{
	Scaleform_Render_ImageScanlineBufferImpl_ctor(apThis, readFormat, width, convertSourceFormat, &apThis->k40, 0x300);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ImageScanlineBuffer_768_ctor

// @f4 0x142301c70  Scaleform/render/imagefiles/Render_ImageFileUtil.h:210
namespace ns_Scaleform_Render_ImageScanlineBuffer_1024_ctor {
struct Object;

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void Scaleform_Render_ImageScanlineBufferImpl_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* Scaleform_Render_ImageScanlineBuffer_1024_ctor(Object* apThis, unsigned __int64 readFormat, unsigned __int64 width, unsigned __int64 convertSourceFormat)
{
	Scaleform_Render_ImageScanlineBufferImpl_ctor(apThis, readFormat, width, convertSourceFormat, &apThis->k40, 0x400);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ImageScanlineBuffer_1024_ctor

// @f4 0x142301ca0  Scaleform/render/imagefiles/Render_ImageFileUtil.h:210
namespace ns_Scaleform_Render_ImageScanlineBuffer_2048_ctor {
struct Object;

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
};

void Scaleform_Render_ImageScanlineBufferImpl_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

Object* Scaleform_Render_ImageScanlineBuffer_2048_ctor(Object* apThis, unsigned __int64 readFormat, unsigned __int64 width, unsigned __int64 convertSourceFormat)
{
	Scaleform_Render_ImageScanlineBufferImpl_ctor(apThis, readFormat, width, convertSourceFormat, &apThis->k40, 0x800);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ImageScanlineBuffer_2048_ctor

// @f4 0x142301cd0  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_ZlibSupportBase_ctor_GFx_ImageSupport(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x142301d10  Scaleform/gfx/GFx_ImageSupport.h:116
namespace ns_Scaleform_GFx_MemoryBufferZlibImage_ctor {
struct ImageDecoder;
struct ImageUpdateSync;
struct ImageFile;
struct ImageHeap;

struct ImageSize
{
    uint32_t width;
    uint32_t height;
};

struct MemoryBufferImage
{
    const void* vtable;
    uint32_t RefCount;
    void* pTexture;
    ImageUpdateSync* pUpdateSync;
    ImageHeap* pInverseMatrix;
    uint32_t Format;
    ImageSize Size;
    uint32_t Use;
    void* FileData_Data_Data;
    size_t FileData_Data_Size;
    size_t FileData_Data_Policy;
    const char* FilePath;
};

struct MemoryBufferZlibImage : MemoryBufferImage
{
    ImageDecoder* Zlib;
    uint16_t ColorTableSize;
    uint32_t BitmapFormatId;
};

extern const void* Scaleform_GFx_MemoryBufferZlibImage_vftable[];

MemoryBufferImage* Scaleform_Render_MemoryBufferImage_ctor(MemoryBufferImage* image, uint32_t format,
    const ImageSize& dimensions, uint32_t useFlags, ImageUpdateSync* updateSync,
    ImageFile* file, size_t offset, size_t length);
void Scaleform_RefCountImpl_AddRef(ImageDecoder* decoder);

MemoryBufferZlibImage* Scaleform_GFx_MemoryBufferZlibImage_ctor(MemoryBufferZlibImage* image, ImageDecoder* zlib,
    uint32_t format, const ImageSize& size, uint32_t bmpFormatId,
    uint16_t colorTableSize, uint32_t use, ImageUpdateSync* sync,
    ImageFile* file, __int64 filePos, size_t length)
{
    Scaleform_Render_MemoryBufferImage_ctor(image, format, size, use, sync, file, filePos, length);
    image->vtable = Scaleform_GFx_MemoryBufferZlibImage_vftable;
    if (zlib)
    {
        Scaleform_RefCountImpl_AddRef(zlib);
    }
    image->Zlib = zlib;
    image->ColorTableSize = colorTableSize;
    image->BitmapFormatId = bmpFormatId;
    return image;
}
}   // namespace ns_Scaleform_GFx_MemoryBufferZlibImage_ctor

// @f4 0x142301db0  Scaleform/gfx/GFx_ImageSupport.cpp:108
namespace ns_Scaleform_GFx_Params_ctor {
struct Params;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Params
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7ff];
    unsigned char m840; // +0x840
    uint8_t pad841[0x43f];
    unsigned char mc80; // +0xc80
    uint8_t padc81[0xf];
    void* mc90; // +0xc90
    uint8_t padc98[0x8];
    void* mca0; // +0xca0
    uint8_t padca8[0x818];
    unsigned char m14c0; // +0x14c0
    uint8_t pad14c1[0x83f];
    unsigned char m1d00; // +0x1d00
    uint8_t pad1d01[0x83f];
    void* m2540; // +0x2540
    void* m2548; // +0x2548
    void* m2550; // +0x2550
    unsigned char m2558; // +0x2558
    uint8_t pad2559[0x103f];
    void* m3598; // +0x3598
    void* m35a0; // +0x35a0
    int m35a8; // +0x35a8
    unsigned char m35ac; // +0x35ac
};

struct Object2
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object4
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void Scaleform_Render_ImageScanlineBufferImpl_ctor(void*, int, int, int, void*, __int64);
void memset_2(void*, int, void*);

Params* Scaleform_GFx_Params_ctor(Params* apArg1, void* jin, unsigned int width, int format)
{
    Scaleform_Render_ImageScanlineBufferImpl_ctor(apArg1, 3, width, 3, &apArg1->m40, 0x800);
    Object2* sub = (Object2*)&apArg1->m840;
    Scaleform_Render_ImageScanlineBufferImpl_ctor(sub, 9, width, 9, &sub->m40, 0x400);
    Object3* sub2 = (Object3*)&apArg1->mc80;
    Scaleform_Render_ImageScanlineBufferImpl_ctor(sub2, 1, width + 2, 1, &sub2->m40, 0x800);
    Object4* sub3 = (Object4*)&apArg1->m14c0;
    Scaleform_Render_ImageScanlineBufferImpl_ctor(sub3, 1, width + 2, 1, &sub3->m40, 0x800);
    Object5* sub4 = (Object5*)&apArg1->m1d00;
    Scaleform_Render_ImageScanlineBufferImpl_ctor(sub4, 1, width + 2, 1, &sub4->m40, 0x800);
    Object6* sub5 = (Object6*)&apArg1->m2558;
    Scaleform_Render_ImageScanlineBufferImpl_ctor(sub5, 1, width, format, &sub5->m40, 0x1000);
    apArg1->m3598 = 0;
    apArg1->m35a0 = jin;
    apArg1->m35a8 = width;
    apArg1->m35ac = 1;
    apArg1->m2540 = sub2;
    apArg1->m2548 = sub3;
    (&apArg1->m2550)[0] = sub4;
    memset_2(apArg1->mc90, 0, apArg1->mca0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_Params_ctor

// @f4 0x142301f60  Scaleform/gfx/GFx_ImageSupport.cpp:564
namespace ns_Scaleform_GFx_ZlibImageSource_ctor {
struct ZlibImageSource;
struct Arg3;

struct ZlibImageSource
{
	char* p0;
	char pad08[0xc];
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x1c];
	unsigned __int64 u38;
	unsigned short u40;
	char pad42[0x2];
	unsigned int u44;
};

struct Arg3
{
	unsigned int u0;
	unsigned int u4;
};

extern char Scaleform_GFx_ZlibImageSource_vftable[];
void Scaleform_Render_FileImageSource_ctor(ZlibImageSource*, unsigned __int64, unsigned int, unsigned __int64);
void Scaleform_RefCountImpl_AddRef(unsigned __int64);

ZlibImageSource* Scaleform_GFx_ZlibImageSource_ctor(ZlibImageSource* apThis, unsigned __int64 zlib, unsigned __int64 file, Arg3* size, unsigned int bmpFormatId, unsigned int format, unsigned short colorTableSize, unsigned __int64 uncompressedLen)
{
	Scaleform_Render_FileImageSource_ctor(apThis, file, (unsigned int)format, uncompressedLen);
	apThis->p0 = Scaleform_GFx_ZlibImageSource_vftable;
	if (zlib)
	{
	Scaleform_RefCountImpl_AddRef(zlib);
	}
	apThis->u38 = zlib;
	apThis->u40 = (unsigned short)((unsigned short)colorTableSize);
	apThis->u44 = (unsigned int)bmpFormatId;
	unsigned int v0 = size->u4;
	apThis->u14 = size->u0;
	apThis->u18 = v0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_ZlibImageSource_ctor

// @f4 0x1423020a0
namespace ns_Scaleform_Render_MemoryBufferImage_dtor {
class DispatchInterface_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Free(uint64_t) = 0;
};
uint64_t Scaleform_Render_Image_dtor(uint64_t);
class MemoryHeap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Free(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_Render_MemoryBufferImage_dtor(uint64_t self)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self + 0x50);
    const uint32_t atomicValue171 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value61 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
    if (!(atomicValue171 != 0)) {
        const uint64_t value231 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value231);
        reinterpret_cast<MemoryHeap*>(value231)->Free((value61 & 0xfffffffffffffffcULL));
    }
    const uint64_t value361 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(self + 0x38);
    reinterpret_cast<DispatchInterface_32*>(value361)->Free(value431);
    return Scaleform_Render_Image_dtor(self);
}
}   // namespace ns_Scaleform_Render_MemoryBufferImage_dtor

// @f4 0x1423020f0
namespace ns_Scaleform_GFx_MemoryBufferZlibImage_dtor {
class DispatchInterface_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Free(uint64_t) = 0;
};
uint64_t Scaleform_Render_Image_dtor(uint64_t);
class MemoryHeap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Free(uint64_t) = 0;
};
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_GFx_MemoryBufferZlibImage_dtor(uint64_t self)
{
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(self + 0x58);
    if (!(value91 == 0)) {
        Scaleform_RefCountImpl_Release(value91);
    }
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(self + 0x50);
    const uint32_t atomicValue311 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value231 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
    if (!(atomicValue311 != 0)) {
        const uint64_t value371 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value371);
        reinterpret_cast<MemoryHeap*>(value371)->Free((value231 & 0xfffffffffffffffcULL));
    }
    const uint64_t value501 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value571 = *reinterpret_cast<const uint64_t*>(self + 0x38);
    reinterpret_cast<DispatchInterface_40*>(value501)->Free(value571);
    return Scaleform_Render_Image_dtor(self);
}
}   // namespace ns_Scaleform_GFx_MemoryBufferZlibImage_dtor

// @f4 0x142302140
uint64_t Scaleform_Render_ImageScanlineBufferImpl_dtor(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint64_t Scaleform_GFx_Params_dtor(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x3598);
    if (value1 == 0) {
        const uint64_t callResult1 = Scaleform_Render_ImageScanlineBufferImpl_dtor(self + 0x2558);
        const uint64_t callResult2 = Scaleform_Render_ImageScanlineBufferImpl_dtor(self + 0x1d00);
        const uint64_t callResult3 = Scaleform_Render_ImageScanlineBufferImpl_dtor(self + 0x14c0);
        const uint64_t callResult4 = Scaleform_Render_ImageScanlineBufferImpl_dtor(self + 0xc80);
        const uint64_t callResult5 = Scaleform_Render_ImageScanlineBufferImpl_dtor(self + 0x840);
        return Scaleform_Render_ImageScanlineBufferImpl_dtor(self);
    }
    const uint64_t callResult1 = Scaleform_RefCountImpl_Release(value1);
    const uint64_t callResult2 = Scaleform_Render_ImageScanlineBufferImpl_dtor(self + 0x2558);
    const uint64_t callResult3 = Scaleform_Render_ImageScanlineBufferImpl_dtor(self + 0x1d00);
    const uint64_t callResult4 = Scaleform_Render_ImageScanlineBufferImpl_dtor(self + 0x14c0);
    const uint64_t callResult5 = Scaleform_Render_ImageScanlineBufferImpl_dtor(self + 0xc80);
    Scaleform_Render_ImageScanlineBufferImpl_dtor(self + 0x840);
    return Scaleform_Render_ImageScanlineBufferImpl_dtor(self);
}

// @f4 0x1423021c0  Scaleform/gfx/GFx_ImageSupport.h:92
namespace ns_Scaleform_GFx_ZlibImageSource_dtor {
extern const void* const Scaleform_GFx_ZlibImageSource_vftable[];  // this class's vtable (no RTTI name in the executable)

struct ReleasedObject;
void Scaleform_RefCountImpl_Release(ReleasedObject* a_object);  // release

// src: reasoned - destructor of a class without an RTTI name: reset the vtable, release the object at +0x38,
// then run the base destructor.
struct ZlibImageSource
{
	void Scaleform_Render_FileImageSource_dtor();  // base destructor
	void Scaleform_GFx_ZlibImageSource_dtor();

	const void* const* vtable;  // 00
	uint64_t           unk08;   // 08
	uint64_t           unk10;   // 10
	uint64_t           unk18;   // 18
	uint64_t           unk20;   // 20
	uint64_t           unk28;   // 28
	uint64_t           unk30;   // 30
	ReleasedObject*    held;    // 38
};

void ZlibImageSource::Scaleform_GFx_ZlibImageSource_dtor()
{
	vtable = Scaleform_GFx_ZlibImageSource_vftable;
	if (held)
		Scaleform_RefCountImpl_Release(held);
	Scaleform_Render_FileImageSource_dtor();
}
}   // namespace ns_Scaleform_GFx_ZlibImageSource_dtor

// @f4 0x142302200
namespace ns_Scaleform_GFx_MemoryBufferZlibImage_scalar_deleting_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Free(uint64_t) = 0;
};
uint64_t Scaleform_Render_Image_dtor(uint64_t);
class DispatchInterface_64 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Free(uint64_t) = 0;
};
class MemoryHeap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Free(uint64_t) = 0;
};
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_GFx_MemoryBufferZlibImage_scalar_deleting_dtor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    if (!(value131 == 0)) {
        Scaleform_RefCountImpl_Release(value131);
    }
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
    const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>((value291 & 0xfffffffffffffffcULL))->value));
    if (!(atomicValue371 != 0)) {
        const uint64_t value431 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value431);
        reinterpret_cast<MemoryHeap*>(value431)->Free((value291 & 0xfffffffffffffffcULL));
    }
    const uint64_t value561 = Scaleform_Memory_pGlobalHeap;
    const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    reinterpret_cast<DispatchInterface_46*>(value561)->Free(value631);
    Scaleform_Render_Image_dtor(arg1);
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        const uint64_t value871 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value971 = *reinterpret_cast<const uint64_t*>(value871);
        reinterpret_cast<DispatchInterface_64*>(value871)->Free(arg1);
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_MemoryBufferZlibImage_scalar_deleting_dtor

// @f4 0x142302280
namespace ns_Scaleform_GFx_ZlibImageSource_scalar_deleting_dtor {
struct ZlibImageSource;
class MemoryHeap;

struct ZlibImageSource
{
	char* p0;
	char pad08[0x30];
	unsigned __int64 u38;
};

class MemoryHeap
{

public:
	virtual void V0();
	virtual void CreateArena();
	virtual void DestroyArena();
	virtual void ArenaIsEmpty();
	virtual void CreateHeap();
	virtual void SetLimitHandler();
	virtual void SetLimit();
	virtual void AddRef();
	virtual void Release();
	virtual void V9();
	virtual void V10();
	virtual void Realloc();
	virtual void Free(ZlibImageSource*);
};

extern char Scaleform_GFx_ZlibImageSource_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_Render_FileImageSource_dtor(ZlibImageSource*);

ZlibImageSource* Scaleform_GFx_ZlibImageSource_scalar_deleting_dtor(ZlibImageSource* apThis, unsigned int auiArg1)
{
	apThis->p0 = Scaleform_GFx_ZlibImageSource_vftable;
	unsigned __int64 u382 = apThis->u38;
	if (u382)
	{
	Scaleform_RefCountImpl_Release(u382);
	}
	Scaleform_Render_FileImageSource_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->Free(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_GFx_ZlibImageSource_scalar_deleting_dtor

// @f4 0x1423025a0  Scaleform/gfx/GFx_ImageSupport.cpp:569
namespace ns_Scaleform_GFx_ZlibImageSource_Decode {
namespace Scaleform {
typedef struct {
    void Release();
} RefCountVImpl;

namespace Render {
class Palette;
class ImageData {};
}

namespace GFx {
typedef struct {
    unsigned int first;
    unsigned int format;
    unsigned int height;
    unsigned int pitch;
    RefCountVImpl* decoded;
    unsigned int colorTableSize;
} ZlibDecodeParams;

typedef void (*CopyScanline)(unsigned char*, unsigned char const*, unsigned __int64,
                             Render::Palette*, void*);

typedef struct {
    virtual void UnusedVirtual();
    virtual RefCountVImpl* GetImageData(void* data);
} ZlibSupportBase;

class FileImageSource {
public:
    virtual void UnusedVirtual();
    unsigned __int64 baseField08;
    unsigned int width;
    unsigned int height;
    unsigned int pitch;
    unsigned int baseField1c;
    void* sourceData;
    unsigned __int64 baseField28;
    unsigned __int64 baseField30;
};

extern "C" bool Scaleform_GFx_ZlibDecodeColorMapped(ZlibDecodeParams const*, Render::ImageData*,
                                CopyScanline, void*);
extern "C" bool Scaleform_GFx_ZlibDecodeColorMappedAlpha(ZlibDecodeParams const*, Render::ImageData*,
                                CopyScanline, void*);
extern "C" bool Scaleform_GFx_ZlibDecodeRGB16(ZlibDecodeParams const*, Render::ImageData*,
                               CopyScanline, void*);
extern "C" bool Scaleform_GFx_ZlibDecodeRGBA(ZlibDecodeParams const*, Render::ImageData*,
                               CopyScanline, void*);

extern "C" bool Scaleform_GFx_ZlibDecodeRGB24(ZlibDecodeParams const*, Render::ImageData*,
                               CopyScanline, void*);

class ZlibImageSource : public FileImageSource {
public:
    ZlibSupportBase* Zlib;
    unsigned short ColorTableSize;
    unsigned short formatPadding;
    unsigned int BitmapFormatId;

    // src: PC_PDB_2019 0x1423025a0
    virtual bool Decode(Render::ImageData* pdest, CopyScanline copyScanline,
                        void* arg) const;
};

bool ZlibImageSource::Decode(Render::ImageData* pdest, CopyScanline copyScanline,
                             void* arg) const {
    ZlibDecodeParams params;
    params.first = width;
    unsigned int format = BitmapFormatId;
    params.height = height;
    params.pitch = pitch;
    void** vt = *(void***)Zlib;
    params.format = format;
    params.decoded = ((RefCountVImpl* (*)(ZlibSupportBase*, void*))vt[1])(Zlib, sourceData);
    params.colorTableSize = ColorTableSize;

    bool result = false;
    switch (format) {
    case 0:
        result = Scaleform_GFx_ZlibDecodeColorMapped(&params, pdest, copyScanline, arg);
        break;
    case 1:
        result = Scaleform_GFx_ZlibDecodeRGB16(&params, pdest, copyScanline, arg);
        break;
    case 2:
        result = Scaleform_GFx_ZlibDecodeRGB24(&params, pdest, copyScanline, arg);
        break;
    case 3:
        result = Scaleform_GFx_ZlibDecodeColorMappedAlpha(&params, pdest, copyScanline, arg);
        break;
    case 4:
        result = Scaleform_GFx_ZlibDecodeRGBA(&params, pdest, copyScanline, arg);
        break;
    default:
        result = false;
        break;
    }

    if (params.decoded)
        params.decoded->Release();
    return result;
}
}
}
}   // namespace ns_Scaleform_GFx_ZlibImageSource_Decode

// @f4 0x1423026b0  Scaleform/render/imagefiles/Render_ImageFileUtil.h:48
// Returns zero.
int Scaleform_Render_FileImageSource_GetAsImage() { return 0; }

// @f4 0x1423026c0  Scaleform/render/imagefiles/Render_ImageFileUtil.h:91
// Returns its argument unchanged.
void* Scaleform_Render_MemoryBufferImage_GetAsImage(void* object)
{
    return object;
}

// @f4 0x1423026d0  Scaleform/render/imagefiles/Render_ImageFileUtil.h:92
// Returns its argument unchanged.
void* Scaleform_Render_MemoryBufferImage_GetAsMemoryImage(void* object)
{
    return object;
}

// @f4 0x1423026e0  Scaleform/render/imagefiles/Render_ImageFileUtil.h:44
namespace ns_Scaleform_Render_FileImageSource_GetFormat {
struct FileImageSource
{
    uint8_t unk00[0x10];
    uint32_t Format; // 0x10
};

// Returns the 32-bit field at offset 0x10.
uint32_t Scaleform_Render_FileImageSource_GetFormat(const FileImageSource* object)
{
    return object->Format;
}
}   // namespace ns_Scaleform_Render_FileImageSource_GetFormat

// @f4 0x1423026f0  Scaleform/render/imagefiles/Render_ImageFileUtil.h:81
namespace ns_Scaleform_Render_MemoryBufferImage_GetFormat {
struct MemoryBufferImage
{
    uint8_t unk00[0x28];
    uint32_t Format; // 0x28
};

// Returns the 32-bit field at offset 0x28.
uint32_t Scaleform_Render_MemoryBufferImage_GetFormat(const MemoryBufferImage* object)
{
    return object->Format;
}
}   // namespace ns_Scaleform_Render_MemoryBufferImage_GetFormat

// @f4 0x142302700  Scaleform/render/Render_Image.h:1583
namespace ns_Scaleform_Render_ImageCreateArgs_GetHeap {
struct ImageCreateArgs
{
    uint8_t unknown000[8];
    void* pHeap;
    void* GetHeap();
};

extern void* Scaleform_Memory_pGlobalHeap;

void* ImageCreateArgs::GetHeap()
{
    void* result = Scaleform_Memory_pGlobalHeap;
    if (pHeap != nullptr)
        result = pHeap;
    return result;
}
}   // namespace ns_Scaleform_Render_ImageCreateArgs_GetHeap

// @f4 0x142302720  Scaleform/render/imagefiles/Render_ImageFileUtil.h:85
int Scaleform_Render_MemoryBufferImage_GetMipmapCount(void* self) { return 1; }

// @f4 0x142302730  Scaleform/gfx/GFx_ImageSupport.h:98
int Scaleform_GFx_ZlibImageSource_GetMipmapCount(void* self) { return 1; }

// @f4 0x142302740  Scaleform/render/imagefiles/Render_ImageFileUtil.h:177
namespace ns_Scaleform_Render_ImageScanlineBufferImpl_GetReadBuffer {
// Scaleform_Render_ImageScanlineBufferImpl_GetReadBuffer: returns the pointer field at offset 0x10.
// src: reasoned name from the field access shape.
struct ImageScanlineBufferImpl {
    void* f00;
    void* f08;
    void* value10;
    void* GetReadBuffer();
};

void* ImageScanlineBufferImpl::GetReadBuffer() {
    return value10;
}
}   // namespace ns_Scaleform_Render_ImageScanlineBufferImpl_GetReadBuffer

// @f4 0x142302750  Scaleform/render/imagefiles/Render_ImageFileUtil.h:178
namespace ns_Scaleform_Render_ImageScanlineBufferImpl_GetReadSize {
// Scaleform_Render_ImageScanlineBufferImpl_GetReadSize: returns the pointer field at offset 0x20.
// src: reasoned name from the field access shape.
struct ImageScanlineBufferImpl {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* value20;
    void* GetReadSize();
};

void* ImageScanlineBufferImpl::GetReadSize() {
    return value20;
}
}   // namespace ns_Scaleform_Render_ImageScanlineBufferImpl_GetReadSize

// @f4 0x142302760  Scaleform/kernel/sf_array.h:451
// Scaleform_ArrayBase_GetSize_uchar_AllocatorLH: returns the pointer field at offset 0x8.
// src: reasoned name from the field access shape.
struct Unk {
    void* f00;
    void* value08;
};

void* Scaleform_ArrayBase_GetSize_uchar_AllocatorLH(Unk* self) {
    return self->value08;
}

// @f4 0x142302770  Scaleform/render/imagefiles/Render_ImageFileUtil.h:46
struct Value
{
    float element1;
    float element2;
};

struct Source
{
    char prefix[20];
    Value value;
};

Value* Scaleform_Render_FileImageSource_GetSize(const Source* source, Value* destination)
{
    destination->element1 = source->value.element1;
    destination->element2 = source->value.element2;
    return destination;
}

// @f4 0x142302780  Scaleform/render/imagefiles/Render_ImageFileUtil.h:83
namespace ns_Scaleform_Render_MemoryBufferImage_GetSize {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x2c];
	unsigned int u2c;
	unsigned int u30;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
};

Arg1* Scaleform_Render_MemoryBufferImage_GetSize(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u2c;
	apArg1->u4 = apThis->u30;
	return apArg1;
}
}   // namespace ns_Scaleform_Render_MemoryBufferImage_GetSize

// @f4 0x142302790  Scaleform/render/imagefiles/Render_ImageFileUtil.h:45
namespace ns_Scaleform_Render_FileImageSource_GetUse {
struct FileImageSource
{
    uint8_t unk00[0x1C];
    uint32_t Use; // 0x1C
};

// Returns the 32-bit field at offset 0x1C.
uint32_t Scaleform_Render_FileImageSource_GetUse(const FileImageSource* object)
{
    return object->Use;
}
}   // namespace ns_Scaleform_Render_FileImageSource_GetUse

// @f4 0x1423027a0  Scaleform/render/imagefiles/Render_ImageFileUtil.h:82
namespace ns_Scaleform_Render_MemoryBufferImage_GetUse {
struct MemoryBufferImage
{
    uint8_t unk00[0x34];
    uint32_t Use; // 0x34
};

// Returns the 32-bit field at offset 0x34.
uint32_t Scaleform_Render_MemoryBufferImage_GetUse(const MemoryBufferImage* object)
{
    return object->Use;
}
}   // namespace ns_Scaleform_Render_MemoryBufferImage_GetUse

// @f4 0x1423027b0  Scaleform/gfx/GFx_ImageSupport.cpp:69
extern const uint16_t GFx_UndoPremultiplyTable[256];

void Scaleform_GFx_UndoPremultiplyAlpha(uint8_t* rgb, uint8_t alpha)
{
    uint32_t scale = GFx_UndoPremultiplyTable[alpha];
    rgb[0] = static_cast<uint8_t>(((rgb[0] <= alpha ? rgb[0] : alpha) * scale) >> 8);
    rgb[1] = static_cast<uint8_t>(((rgb[1] <= alpha ? rgb[1] : alpha) * scale) >> 8);
    rgb[2] = static_cast<uint8_t>(((rgb[2] <= alpha ? rgb[2] : alpha) * scale) >> 8);
}

// @f4 0x142302820  Scaleform/gfx/GFx_ImageSupport.cpp:117
namespace ns_Scaleform_GFx_UndoPremultiplyAlphaScanline {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ImageSupport.cpp (reduced to what this function needs)
const unsigned short GFx_UndoPremultiplyTable[256] =
{
    65280,65280,32640,21760,16320,13056,10880, 9325, 8160, 7253, 6528, 5934, 5440, 5021, 4662, 4352,
     4080, 3840, 3626, 3435, 3264, 3108, 2967, 2838, 2720, 2611, 2510, 2417, 2331, 2251, 2176, 2105,
     2040, 1978, 1920, 1865, 1813, 1764, 1717, 1673, 1632, 1592, 1554, 1518, 1483, 1450, 1419, 1388,
     1360, 1332, 1305, 1280, 1255, 1231, 1208, 1186, 1165, 1145, 1125, 1106, 1088, 1070, 1052, 1036,
     1020, 1004,  989,  974,  960,  946,  932,  919,  906,  894,  882,  870,  858,  847,  836,  826,
      816,  805,  796,  786,  777,  768,  759,  750,  741,  733,  725,  717,  709,  701,  694,  687,
      680,  672,  666,  659,  652,  646,  640,  633,  627,  621,  615,  610,  604,  598,  593,  588,
      582,  577,  572,  567,  562,  557,  553,  548,  544,  539,  535,  530,  526,  522,  518,  514,
      510,  506,  502,  498,  494,  490,  487,  483,  480,  476,  473,  469,  466,  462,  459,  456,
      453,  450,  447,  444,  441,  438,  435,  432,  429,  426,  423,  421,  418,  415,  413,  410,
      408,  405,  402,  400,  398,  395,  393,  390,  388,  386,  384,  381,  379,  377,  375,  373,
      370,  368,  366,  364,  362,  360,  358,  356,  354,  352,  350,  349,  347,  345,  343,  341,
      340,  338,  336,  334,  333,  331,  329,  328,  326,  324,  323,  321,  320,  318,  316,  315,
      313,  312,  310,  309,  307,  306,  305,  303,  302,  300,  299,  298,  296,  295,  294,  292,
      291,  290,  288,  287,  286,  285,  283,  282,  281,  280,  278,  277,  276,  275,  274,  273,
      272,  270,  269,  268,  267,  266,  265,  264,  263,  262,  261,  260,  259,  258,  257,  256
};

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef size_t UPInt;

template <class T> class Ptr {
public:
	T* pPtr;
};

namespace Render {

class Palette;

enum ImageFormat {
	Image_None = 0
};

namespace JPEG {
	class Input;
}

class ImageScanlineBufferImpl {
	typedef void (__stdcall* CopyFunc)(UByte* pd, const UByte* ps, UPInt size, Palette* psrcColorMap, void* arg);

	ImageFormat ReadFormat, ConvertSourceFormat;
	unsigned Width;
	UByte *pReadScanline, *pConvertScanline;
	UPInt ReadScanlineSize, ConvertScanlineSize;
	CopyFunc pConvertFunc;
	bool BuffersAllocated;

public:
	UByte* GetReadBuffer() const { return pReadScanline; }
	UPInt GetReadSize() const { return ReadScanlineSize; }
};

template <int SZ>
class ImageScanlineBuffer : public ImageScanlineBufferImpl {
	UByte TempBuffer[SZ];

public:
	ImageScanlineBuffer() {}
};

} // namespace Render

namespace GFx {

class File;

// Helper routine to undo pre-multiply by alpha, stored in SWF files.
// src: Scaleform GFx 4.3.28 GFx_ImageSupport.cpp:68
inline static void UndoPremultiplyAlpha(UByte* prgb, UByte a)
{
	unsigned undoVal = GFx_UndoPremultiplyTable[a];
	prgb[0] = UByte((undoVal * ((prgb[0] <= a) ? prgb[0] : a)) >> 8);
	prgb[1] = UByte((undoVal * ((prgb[1] <= a) ? prgb[1] : a)) >> 8);
	prgb[2] = UByte((undoVal * ((prgb[2] <= a) ? prgb[2] : a)) >> 8);
}

namespace {
struct Params
{
	Render::ImageScanlineBuffer<1024*2> SourceScanline;
	Render::ImageScanlineBuffer<1024> AlphaScanline;

	Render::ImageScanlineBuffer<1024*2> ScanlineWithAlpha0;
	Render::ImageScanlineBuffer<1024*2> ScanlineWithAlpha1;
	Render::ImageScanlineBuffer<1024*2> ScanlineWithAlpha2;
	Render::ImageScanlineBuffer<1024*2>* ScanlineWithAlphas[3];
	Render::ImageScanlineBuffer<1024*4> FinalScanline;
	Ptr<File> ZlibFile;
	Render::JPEG::Input* Jin;
	unsigned Width;
	bool Success;
};
}

// A special filter to restore lost colors after the alpha-premultiplication operation per scanline.
// src: PC_PDB_2019 0x142302820; Scaleform GFx 4.3.28 GFx_ImageSupport.cpp:116
void UndoPremultiplyAlphaScanline(Params& params)
{
	UByte* imgSl = params.FinalScanline.GetReadBuffer();
	const UByte* line0 = params.ScanlineWithAlphas[0]->GetReadBuffer();
	const UByte* line1 = params.ScanlineWithAlphas[1]->GetReadBuffer();
	const UByte* line2 = params.ScanlineWithAlphas[2]->GetReadBuffer();
	memcpy(imgSl, line1 + 4, params.FinalScanline.GetReadSize());
	for (unsigned x = 0; x < params.Width; ++x)
	{
		const UByte* pl1 = line1 + x * 4 + 4;
		const UByte* p5 = pl1;
		UByte* pi = imgSl + x * 4;

		if (pi[3] < 16)
		{
			const UByte* pl0 = line0 + x * 4 + 4;
			const UByte* pl2 = line2 + x * 4 + 4;
			const UByte* p1 = pl0 - 4;
			const UByte* p2 = pl0;
			const UByte* p3 = pl0 + 4;
			const UByte* p4 = pl1 - 4;
			const UByte* p6 = pl1 + 4;
			const UByte* p7 = pl2 - 4;
			const UByte* p8 = pl2;
			const UByte* p9 = pl2 + 4;

			unsigned den = unsigned(p1[3]) + p2[3] + p3[3] + p4[3] + p5[3] + p6[3] + p7[3] + p8[3] + p9[3];
			if (den)
			{
				unsigned r = ((p1[0] + p2[0] + p3[0] + p4[0] + p5[0] + p6[0] + p7[0] + p8[0] + p9[0]) << 8) / den;
				unsigned g = ((p1[1] + p2[1] + p3[1] + p4[1] + p5[1] + p6[1] + p7[1] + p8[1] + p9[1]) << 8) / den;
				unsigned b = ((p1[2] + p2[2] + p3[2] + p4[2] + p5[2] + p6[2] + p7[2] + p8[2] + p9[2]) << 8) / den;
				pi[0] = UByte((r <= 255) ? r : 255);
				pi[1] = UByte((g <= 255) ? g : 255);
				pi[2] = UByte((b <= 255) ? b : 255);
			}
		}
		else
		{
			UndoPremultiplyAlpha(pi, pi[3]);
		}
	}
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_UndoPremultiplyAlphaScanline
