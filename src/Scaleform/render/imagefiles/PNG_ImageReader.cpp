// Functions of Scaleform/render/imagefiles/PNG_ImageReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <setjmp.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/Member8_Object.h"
#include "shared/RefCounted.h"

// @f4 0x142421020  Scaleform/render/imagefiles/Render_ImageFileUtil.h:142
struct Object;

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

void Scaleform_Render_FileHeaderReaderImpl_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned char);

Object* Scaleform_Render_FileHeaderReader_8_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Scaleform_Render_FileHeaderReaderImpl_ctor(apThis, auiArg1, auiArg2, auiArg3, &apThis->k8, 8);
	return apThis;
}

// @f4 0x142421190  Scaleform/render/imagefiles/PNG_ImageReader.cpp:420
extern const unsigned char Scaleform_Render_PNG_MemoryBufferImage_vftable[]; // Scaleform::Render::PNG::MemoryBufferImage vftable // src: PDB 1.10.155

struct ImageUpdateSync;
struct File;

// Scaleform::Render::MemoryBufferImage::MemoryBufferImage // src: PDB 1.10.155
extern "C" void Scaleform_Render_MemoryBufferImage_ctor(void* pThis, int format, const void* size, unsigned int use,
                              ImageUpdateSync* sync, File* file, __int64 filePos,
                              unsigned __int64 length);

// Scaleform::Render::PNG::MemoryBufferImage::MemoryBufferImage // src: PDB 1.10.155
void* Scaleform_Render_PNG_MemoryBufferImage_ctor(void* pThis, int format, const void* size, unsigned int use,
                   ImageUpdateSync* sync, File* file, __int64 filePos,
                   unsigned __int64 length)
{
    Scaleform_Render_MemoryBufferImage_ctor(pThis, format, size, use, sync, file, filePos, length);
    *(const unsigned char**)pThis = Scaleform_Render_PNG_MemoryBufferImage_vftable;
    return pThis;
}

// @f4 0x1424211e0  Scaleform/kernel/SF_File.h:512
struct MemoryFile;
struct String;
struct Object3;

struct MemoryFile
{
    void* volatile m0; // +0x0
    int RefCount; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    char pad11[7u];
    void* __restrict m18; // +0x18
    int FileSize; // +0x20
    int FileIndex; // +0x24
    unsigned char m28; // +0x28
};

struct String
{
    void* pData; // +0x0
};

struct Object3
{
    unsigned __int64 m0; // +0x0
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern bool Scaleform_MemoryFile_vftable[];
void Scaleform_String_ctor_SF_String(void*, void*, void*, int);

void* Scaleform_MemoryFile_ctor_String(MemoryFile* apArg1, String* apArg2, void* apArg3, int32_t apArg4)
{
    apArg1->m0 = Scaleform_RefCountImplCore_vftable;
    (&apArg1->m0)[0] = Scaleform_MemoryFile_vftable;
    (&apArg1->RefCount)[0] = 1;
    Scaleform_String_ctor_SF_String(&apArg1->m10, apArg2, apArg3, apArg4);
    (&apArg1->m18)[0] = apArg3;
    (&apArg1->FileSize)[0] = apArg4;
    (&apArg1->FileIndex)[0] = 0;
    apArg1->m28 = (((((Object3*)(0xfffffffffffffffc & ((unsigned __int64)(apArg2->pData))))->m0 & 0x7fffffffffffffff) != 0 && apArg3) && 0 < apArg4 ? 1 : 0);
    return apArg1;
}

// @f4 0x142421280  Scaleform/render/imagefiles/PNG_ImageReader.cpp:442
namespace ns_Scaleform_Render_PNG_PNGFileImageSource_ctor {
struct PNGFileImageSource;

struct PNGFileImageSource
{
	char* p0;
	char pad08[0x30];
	unsigned int SourceFormat;
	char pad3c[0x4];
	unsigned __int64 pOriginalInput;
};

extern char Scaleform_Render_PNG_PNGFileImageSource_vftable[];
void Scaleform_Render_FileImageSource_ctor(PNGFileImageSource*, unsigned __int64, unsigned __int64, unsigned int);

PNGFileImageSource* Scaleform_Render_PNG_PNGFileImageSource_ctor(PNGFileImageSource* apThis, unsigned __int64 file, unsigned __int64 format)
{
	Scaleform_Render_FileImageSource_ctor(apThis, file, format, 0);
	apThis->p0 = Scaleform_Render_PNG_PNGFileImageSource_vftable;
	apThis->SourceFormat = 0;
	apThis->pOriginalInput = 0;
	return apThis;
}
}   // namespace ns_Scaleform_Render_PNG_PNGFileImageSource_ctor

// @f4 0x142421310  Scaleform/render/imagefiles/PNG_ImageReader.cpp:403
namespace ns_Scaleform_Render_PNG_LibPNGInput_dtor {
extern "C" void* Scaleform_Render_PNG_LibPNGInput_vftable;
extern "C" void* Scaleform_Render_PNG_Input_vftable;
extern "C" void png_destroy_read_struct(void* self, void* ptr, bool flag);
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);

struct LibPNGInput {
    void* vtable;
    uint8_t unk08[0x190];
    void* pFile;
    uint8_t IsInitialized;
};

extern "C" void Scaleform_Render_PNG_LibPNGInput_dtor(LibPNGInput* self)
{
    self->vtable = &Scaleform_Render_PNG_LibPNGInput_vftable;
    if (self->IsInitialized != 0) {
        png_destroy_read_struct(&self->unk08[0], &self->unk08[8], false);
    }
    if (self->pFile != nullptr) {
        Scaleform_RefCountImpl_Release(self->pFile);
    }
    self->vtable = &Scaleform_Render_PNG_Input_vftable;
}
}   // namespace ns_Scaleform_Render_PNG_LibPNGInput_dtor

// @f4 0x142421360
namespace ns_Scaleform_Render_PNG_MemoryBufferImage_dtor {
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

uint64_t Scaleform_Render_PNG_MemoryBufferImage_dtor(uint64_t self)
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
}   // namespace ns_Scaleform_Render_PNG_MemoryBufferImage_dtor

// @f4 0x1424213b0  Scaleform/render/imagefiles/PNG_ImageReader.cpp:445
namespace ns_Scaleform_Render_PNG_PNGFileImageSource_dtor {
struct PNGFileImageSource;
class Input;

struct PNGFileImageSource
{
	char* p0;
	char pad08[0x38];
	Input* pOriginalInput;
};

class Input
{

public:
	virtual void V0(unsigned int);
};

extern char Scaleform_Render_PNG_PNGFileImageSource_vftable[];
void Scaleform_Render_FileImageSource_dtor(PNGFileImageSource*);

void Scaleform_Render_PNG_PNGFileImageSource_dtor(PNGFileImageSource* apThis)
{
	apThis->p0 = Scaleform_Render_PNG_PNGFileImageSource_vftable;
	Input* p402 = apThis->pOriginalInput;
	if (p402)
	{
	p402->V0(1);
	}
	Scaleform_Render_FileImageSource_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_PNG_PNGFileImageSource_dtor

// @f4 0x142421400
namespace ns_Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_PNG {
extern void* Scaleform_Render_ImageFileHandler_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_PNG(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_ImageFileHandler_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ImageFileReader_Mixin_scalar_deleting_dtor_PNG

// @f4 0x142421430
namespace ns_Scaleform_Render_ImageFileWriter_Mixin_scalar_deleting_dtor {
extern void* Scaleform_Render_ImageFileHandler_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_ImageFileWriter_Mixin_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_ImageFileHandler_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ImageFileWriter_Mixin_scalar_deleting_dtor

// @f4 0x142421460
extern void* Scaleform_Render_ImageFileHandler_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_PNG_FileReader_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_ImageFileHandler_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}

// @f4 0x142421490
namespace ns_Scaleform_Render_PNG_FileWriter_scalar_deleting_dtor {
extern void* Scaleform_Render_ImageFileHandler_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_PNG_FileWriter_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_ImageFileHandler_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_PNG_FileWriter_scalar_deleting_dtor

// @f4 0x1424214c0
namespace ns_Scaleform_Render_ImageFileWriter_scalar_deleting_dtor {
extern void* Scaleform_Render_ImageFileHandler_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_ImageFileWriter_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_ImageFileHandler_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_ImageFileWriter_scalar_deleting_dtor

// @f4 0x1424214f0
namespace ns_Scaleform_Render_PNG_Input_scalar_deleting_dtor {
extern "C" void* Scaleform_Render_PNG_Input_vftable;
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void* Scaleform_Render_PNG_Input_scalar_deleting_dtor(void* self, uint32_t flags)
{
    *reinterpret_cast<void**>(self) = &Scaleform_Render_PNG_Input_vftable;
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtable = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(mgr, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_PNG_Input_scalar_deleting_dtor

// @f4 0x142421530
namespace ns_Scaleform_Render_PNG_LibPNGInput_scalar_deleting_dtor {
struct LibPNGInput;
class MemoryHeap;

struct Member10_Object
{
	char data[0x188];
};

struct LibPNGInput
{
	char* p0;
	Member8_Object k8;
	Member10_Object k10;
	unsigned __int64 pFile;
	unsigned char IsInitialized;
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
	virtual void Free(LibPNGInput*);
};

extern char Scaleform_Render_PNG_LibPNGInput_vftable[];
extern char Scaleform_Render_PNG_Input_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void png_destroy_read_struct(void*, void*, unsigned int);
void Scaleform_RefCountImpl_Release(unsigned __int64);

LibPNGInput* Scaleform_Render_PNG_LibPNGInput_scalar_deleting_dtor(LibPNGInput* apThis, unsigned int auiArg1)
{
	apThis->p0 = Scaleform_Render_PNG_LibPNGInput_vftable;
	if (apThis->IsInitialized)
	{
	png_destroy_read_struct(&apThis->k8, &apThis->k10, 0);
	}
	unsigned __int64 u1982 = apThis->pFile;
	if (u1982)
	{
	Scaleform_RefCountImpl_Release(u1982);
	}
	apThis->p0 = Scaleform_Render_PNG_Input_vftable;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->Free(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_Render_PNG_LibPNGInput_scalar_deleting_dtor

// @f4 0x1424215b0
namespace ns_Scaleform_Render_PNG_MemoryBufferImage_scalar_deleting_dtor {
extern "C" void Scaleform_Render_Image_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct MemoryBufferImage {
    uint8_t unk00[0x38];
    void* FileData_Data_Data;
    uint8_t unk40[0x10];
    void* FilePath;
};

extern "C" MemoryBufferImage* Scaleform_Render_PNG_MemoryBufferImage_scalar_deleting_dtor(MemoryBufferImage* self, uint32_t flags)
{
    RefCounted* rdx = reinterpret_cast<RefCounted*>(
        reinterpret_cast<uintptr_t>(self->FilePath) & 0xFFFFFFFFFFFFFFFCULL);
    if (_InterlockedDecrement(&rdx->refCount) == 0) {
        void* rcx = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(rcx, rdx);
    }
    {
        void* rcx = Scaleform_Memory_pGlobalHeap;
        void* rdx2 = self->FileData_Data_Data;
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(rcx, rdx2);
    }
    Scaleform_Render_Image_dtor(self);
    if (flags & 1) {
        void* rcx = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(rcx, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_PNG_MemoryBufferImage_scalar_deleting_dtor

// @f4 0x142421620
namespace ns_Scaleform_Render_PNG_PNGFileImageSource_scalar_deleting_dtor {
// src: reasoned name unknown; kept as the placeholder.
// Scalar deleting destructor shape: resets the vtable, destroys the owned
// object at +0x40, runs the base teardown and optionally returns the memory
// to the allocator singleton.

struct Input {
    virtual void Destroy(uint32_t flags);
};

struct MemoryHeap {
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* p);
};

struct PNGFileImageSource {
    void* vtable;
    uint8_t CreateArena[0x40 - 0x08];
    Input* owned;

    PNGFileImageSource* Scaleform_Render_PNG_PNGFileImageSource_scalar_deleting_dtor(uint32_t flags);
};

extern void* Scaleform_Render_PNG_PNGFileImageSource_vftable;
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_FileImageSource_dtor(PNGFileImageSource* self);

PNGFileImageSource* PNGFileImageSource::Scaleform_Render_PNG_PNGFileImageSource_scalar_deleting_dtor(uint32_t flags)
{
    vtable = &Scaleform_Render_PNG_PNGFileImageSource_vftable;
    if (owned) {
        owned->Destroy(1);
    }
    Scaleform_Render_FileImageSource_dtor(this);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace ns_Scaleform_Render_PNG_PNGFileImageSource_scalar_deleting_dtor

// @f4 0x1424217a0  Scaleform/render/imagefiles/PNG_ImageReader.cpp:517
namespace ns_Scaleform_Render_PNG_FileReader_CreateInput {
struct File {
    virtual void vf00();
    virtual void GetFilePath();
    virtual bool IsValid();   // vtable[2] at offset 0x10
};

struct MemoryHeap {
    virtual void* vf00();
    virtual void* CreateArena();
    virtual void* DestroyArena();
    virtual void* ArenaIsEmpty();
    virtual void* CreateHeap();
    virtual void* SetLimitHandler();
    virtual void* SetLimit();
    virtual void* AddRef();
    virtual void* Release();
    virtual void* vf09();
    virtual void* Allocate(size_t count, int flags);   // vtable[10] at offset 0x50
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct LibPNGInput {
    virtual void vf00(int);   // vtable[0]
};

void* Scaleform_Render_PNG_LibPNGInput_ctor(void* ptr, void* arg2);

struct FileReader {
    void* Scaleform_Render_PNG_FileReader_CreateInput(File* arg2);
};

void* FileReader::Scaleform_Render_PNG_FileReader_CreateInput(File* pin) {
    if (!pin) return nullptr;
    if (!pin->IsValid()) return nullptr;
    void* ptr = Scaleform_Memory_pGlobalHeap->Allocate(0x1a8, 0);
    if (!ptr) return nullptr;
    void* result = Scaleform_Render_PNG_LibPNGInput_ctor(ptr, pin);
    if (!result) return nullptr;
    if (*(uint8_t*)((char*)result + 0x1a0) != 0) return result;
    ((LibPNGInput*)result)->vf00(1);
    return nullptr;
}
}   // namespace ns_Scaleform_Render_PNG_FileReader_CreateInput

// @f4 0x142421eb0  Scaleform/render/imagefiles/PNG_ImageReader.cpp:461
namespace ns_Scaleform_Render_PNG_PNGFileImageSource_Decode {
struct PNGFileImageSource;
class Input;

struct PNGFileImageSource
{
	char pad00[0x10];
	unsigned int Format;
	char pad14[0x2c];
	Input* pOriginalInput;
};

class Input
{

public:
	virtual void V0();
	virtual void ReadData();
	virtual void ReadScanline();
	virtual unsigned char Decode(unsigned int, unsigned __int64, unsigned __int64, unsigned __int64);
};

unsigned char Scaleform_Render_PNG_PNGFileImageSource_Decode(PNGFileImageSource* apThis, unsigned __int64 pdest, unsigned __int64 copyScanline, unsigned __int64 arg)
{
	Input* p402 = apThis->pOriginalInput;
	if (p402)
	{
	unsigned char r0 = p402->Decode(apThis->Format, pdest, copyScanline, arg);
	return (unsigned char)r0;
	}
	return 0;
}
}   // namespace ns_Scaleform_Render_PNG_PNGFileImageSource_Decode

// @f4 0x142421ef0  Scaleform/render/imagefiles/PNG_ImageReader.cpp:80
namespace ns_Scaleform_Render_PNG_GFxPngReadInfo {
// Scaleform PNG image reader (Scaleform/Render/ImageFiles/PNG_ImageReader.cpp): reads the PNG header through libpng,
// sets up the transforms that turn every image into 8-bit RGB(A), applies the file gamma against a 2.2 screen gamma
// and records the final size, format and row pitch. Returns 0 when libpng reports an error. Real name unknown.

struct png_struct_def;
struct png_info_def;

// The CRT longjmp, through its import thunk (the address libpng is handed).
void longjmp_2(jmp_buf env, int value);

// libpng (statically linked into Scaleform): the functions this reader calls.
jmp_buf* png_set_longjmp_fn(png_struct_def* png_ptr, void (*longjmp_fn)(jmp_buf, int), size_t jmp_buf_size); // png_set_longjmp_fn
void png_set_sig_bytes(png_struct_def* png_ptr, int num_bytes);                     // png_set_sig_bytes
void png_read_info(png_struct_def* png_ptr, png_info_def* info_ptr);           // png_read_info
unsigned int png_get_IHDR(png_struct_def* png_ptr, png_info_def* info_ptr, unsigned int* width,
                           unsigned int* height, int* bit_depth, int* color_type, int* interlace_method,
                           int* compression_method, int* filter_method);       // png_get_IHDR
void png_set_strip_16(png_struct_def* png_ptr);                                   // png_set_strip_16
void png_set_palette_to_rgb(png_struct_def* png_ptr);                                   // png_set_palette_to_rgb
void png_set_expand_gray_1_2_4_to_8(png_struct_def* png_ptr);                                   // png_set_expand_gray_1_2_4_to_8
unsigned int png_get_valid(png_struct_def* png_ptr, png_info_def* info_ptr, unsigned int flag); // png_get_valid
void png_set_tRNS_to_alpha(png_struct_def* png_ptr);                                   // png_set_tRNS_to_alpha
void png_set_gray_to_rgb(png_struct_def* png_ptr);                                   // png_set_gray_to_rgb
unsigned int png_get_gAMA(png_struct_def* png_ptr, png_info_def* info_ptr, double* file_gamma); // png_get_gAMA
void png_set_gamma(png_struct_def* png_ptr, double screen_gamma, double file_gamma);   // png_set_gamma
void png_read_update_info(png_struct_def* png_ptr, png_info_def* info_ptr);           // png_read_update_info
size_t png_get_rowbytes(png_struct_def* png_ptr, png_info_def* info_ptr);         // png_get_rowbytes

// The reader's libpng state.
struct PngContext {
    int Scaleform_Render_PNG_GFxPngReadInfo();

    png_struct_def* png_ptr;       // 00
    png_info_def* info_ptr;        // 08
    unsigned int width;         // 10
    unsigned int height;        // 14
    int bitDepth;               // 18
    int colorType;              // 1c
    int interlaceType;          // 20
    unsigned int ulRowBytes;      // 24
};

int PngContext::Scaleform_Render_PNG_GFxPngReadInfo()
{
    if (setjmp(*png_set_longjmp_fn(png_ptr, longjmp_2, sizeof(jmp_buf))))
        return 0;

    png_set_sig_bytes(png_ptr, 8);
    png_read_info(png_ptr, info_ptr);
    png_get_IHDR(png_ptr, info_ptr, &width, &height, &bitDepth, &colorType, &interlaceType, 0, 0);

    if (bitDepth == 16)
        png_set_strip_16(png_ptr);
    if (colorType == 3)
        png_set_palette_to_rgb(png_ptr);
    if (bitDepth < 8)
        png_set_expand_gray_1_2_4_to_8(png_ptr);
    if (png_get_valid(png_ptr, info_ptr, 0x10))
        png_set_tRNS_to_alpha(png_ptr);
    if (colorType == 0 || colorType == 4)
        png_set_gray_to_rgb(png_ptr);

    double dGamma;
    if (png_get_gAMA(png_ptr, info_ptr, &dGamma))
        png_set_gamma(png_ptr, 2.2, dGamma);

    png_read_update_info(png_ptr, info_ptr);
    png_get_IHDR(png_ptr, info_ptr, &width, &height, &bitDepth, &colorType, &interlaceType, 0, 0);
    ulRowBytes = (unsigned int)png_get_rowbytes(png_ptr, info_ptr);
    return 1;
}
}   // namespace ns_Scaleform_Render_PNG_GFxPngReadInfo

// @f4 0x142422080  Scaleform/render/imagefiles/png_imagefile.h:46
// Returns the fixed value 0x4; what the value means is not known yet.
int Scaleform_Render_PNG_FileReader_GetFormat()
{
    return 0x4;
}

// @f4 0x142422090  Scaleform/render/imagefiles/png_imagefile.h:59
// Returns the fixed value 0x4; what the value means is not known yet.
int Scaleform_Render_PNG_FileWriter_GetFormat()
{
    return 0x4;
}

// @f4 0x1424220a0  Scaleform/render/imagefiles/PNG_ImageReader.cpp:454
// Returns the fixed value 0x1; what the value means is not known yet.
int Scaleform_Render_PNG_PNGFileImageSource_GetMipmapCount()
{
    return 0x1;
}

// @f4 0x1424220b0  Scaleform/render/imagefiles/Render_ImageFileUtil.h:128
struct FileHeaderReaderImpl
{
    uint64_t pHeader; // 0x00
    uint64_t GetPtr() const;
};

// Returns the 64-bit field at offset 0x0.
uint64_t FileHeaderReaderImpl::GetPtr() const
{
    return pHeader;
}

// @f4 0x1424220c0  Scaleform/render/imagefiles/PNG_ImageReader.cpp:245
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword18To0And1CTo4(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[6];
    dest[1] = src[7];
    return dest;
}

// @f4 0x1424220d0  Scaleform/render/imagefiles/PNG_ImageReader.cpp:205
// src: REASONED reads an unsigned field at a fixed offset.
uint8_t ReadByteAt1A0(const uint8_t* fields) {
    return fields[416];
}

// @f4 0x1424220e0  Scaleform/render/imagefiles/Render_ImageFile.h:113
// Always true (a trivial override).
bool Scaleform_Render_ImageFileWriter_IsWriter()
{
    return true;
}

// @f4 0x142422160  Scaleform/render/imagefiles/PNG_ImageReader.cpp:170
// Scaleform_Render_PNG_LibPNGInput_ReadData: 23 bytes.

// The callee operates on a stored object at offset +8 of the receiver.
extern "C" void png_read_image(void* object);

struct OwnerHolder {
    void* reserved; // +0x00
    void* object;   // +0x08
};

// src: reasoned name — passes the held object to png_read_image and reports success.
int Scaleform_Render_PNG_LibPNGInput_ReadData(OwnerHolder* self)
{
    png_read_image(self->object);
    return true;
}

// @f4 0x142422230  Scaleform/render/imagefiles/PNG_ImageReader.cpp:502
namespace ns_Scaleform_Render_PNG_FileReader_ReadImageSource {
struct MemoryHeap {
    virtual void Unk_00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Unk_09();
    virtual __int64 Unk_0A(int, int);
};
typedef unsigned char (*Callback)(__int64);
typedef void (*Callback2)(__int64);

extern unsigned char Scaleform_Render_PNG_PNGFileImageSource_vftable[];
extern __int64 Scaleform_Memory_pGlobalHeap;
unsigned char Scaleform_Render_PNG_PNGFileImageSource_ReadHeader(__int64);
void Scaleform_Render_FileImageSource_ctor(__int64, __int64, int, int);

__int64 Scaleform_Render_PNG_FileReader_ReadImageSource(__int64 unused, __int64 file, __int64 args)
{
    __int64 ptr;
    __int64 result;
    __int64 value;
    if (file != 0) {
        if (((Callback)*(__int64*)((char*)*(__int64*)file + 0x10))(file) != 0) {
            ptr = ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Unk_0A((int)(unsigned int)(0 + 72), 0);
            result = ptr;
            if (ptr != 0) {
                Scaleform_Render_FileImageSource_ctor(ptr, file, (unsigned int)*(int*)(args + 0x20), 0);
                value = result;
                *(int*)(result + 0x38) = 0;
                *(__int64*)(result + 0x40) = 0;
                *(__int64*)result = (__int64)Scaleform_Render_PNG_PNGFileImageSource_vftable;
                if (Scaleform_Render_PNG_PNGFileImageSource_ReadHeader(value) != 0) goto done;
                ((Callback2)*(__int64*)((char*)*(__int64*)result + 0x10))(result);
            }
            result = 0;
            done:
            return result;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_PNG_FileReader_ReadImageSource

// @f4 0x1424222e0  Scaleform/render/imagefiles/PNG_ImageReader.cpp:176
namespace ns_Scaleform_Render_PNG_LibPNGInput_ReadScanline {
struct LibPNGInput;

struct LibPNGInput
{
	char pad00[0x8];
	unsigned __int64 Context_png_ptr;
};

void png_read_row(unsigned __int64, unsigned __int64, unsigned int);

unsigned int Scaleform_Render_PNG_LibPNGInput_ReadScanline(LibPNGInput* apThis, unsigned __int64 prgbData)
{
	png_read_row(apThis->Context_png_ptr, prgbData, 0);
	return 1;
}
}   // namespace ns_Scaleform_Render_PNG_LibPNGInput_ReadScanline

// @f4 0x142422300  Scaleform/render/imagefiles/PNG_ImageReader.cpp:208
namespace ns_Scaleform_Render_PNG_LibPNGInput_StartImage {
struct LibPNGInput;
struct File;

struct LibPNGInput
{
    uint8_t pad0[0x8];
    void* Context_png_ptr; // +0x8
    void* Context_info_ptr; // +0x10
    uint8_t pad18[0x180];
    File* pFile_pObject; // +0x198
    unsigned char IsInitialized; // +0x1a0
    bool StartImage();
};

struct File
{
    virtual void vf0();
    virtual void GetFilePath();
    virtual void IsValid();
    virtual void IsWritable();
    virtual void Tell();
    virtual void LTell();
    virtual void GetLength();
    virtual void LGetLength();
    virtual void GetErrorCode();
    virtual void Write();
    virtual void Read();
    virtual void* SkipBytes(int);
    virtual void BytesAvailable();
    virtual void Flush();
    virtual void Seek();
    virtual void LSeek();
    virtual void* SeekToBegin();
};

int Scaleform_Render_PNG_GFxPngReadInfo(void*);
void Scaleform_Render_PNG_png_error_handler();
void Scaleform_Render_PNG_png_read_data();
void* png_create_info_struct(void*);
void* png_create_read_struct(const char*, void*, void (*)(), int);
void* png_destroy_read_struct(void*, void*, int);
void* png_set_read_fn(void*, void*, void (*)());

bool LibPNGInput::StartImage()
{
    if (IsInitialized != 0)
    {
        return true;
    }
    pFile_pObject->SeekToBegin();
    pFile_pObject->SkipBytes(8);
    void* result3 = png_create_read_struct("1.5.13", &Context_png_ptr, Scaleform_Render_PNG_png_error_handler, 0);
    Context_png_ptr = result3;
    if (result3 == 0)
    {
        return 0;
    }
    void* result4 = png_create_info_struct(result3);
    Context_info_ptr = result4;
    if (result4 == 0)
    {
        png_destroy_read_struct(&Context_png_ptr, 0, 0);
        return false;
    }
    png_set_read_fn(Context_png_ptr, pFile_pObject, Scaleform_Render_PNG_png_read_data);
    int result7 = Scaleform_Render_PNG_GFxPngReadInfo(&Context_png_ptr);
    if (result7 == 0)
    {
        png_destroy_read_struct(&Context_png_ptr, &Context_info_ptr, 0);
        return false;
    }
    IsInitialized = 1;
    return true;
}
}   // namespace ns_Scaleform_Render_PNG_LibPNGInput_StartImage

// @f4 0x1424226a0  Scaleform/render/imagefiles/PNG_ImageReader.cpp:54
namespace ns_Scaleform_Render_PNG_png_error_handler {
struct ErrorReport
{
    uint8_t unk00[0x28];
    char message[0x64];
};

void strcpy_s_2(char* dest, size_t size, const char* src);
void strncpy_s_2(char* dest, size_t size, const char* src, size_t count);
ErrorReport* png_get_error_ptr();
void png_longjmp(void* context, int code);

void Scaleform_Render_PNG_png_error_handler(void* png_ptr, const char* msg)
{
    size_t length = strlen(msg);

    ErrorReport* report = png_get_error_ptr();

    if (length < 100)
        strcpy_s_2(report->message, 100, msg);
    else {
        strncpy_s_2(report->message, 100, msg, 99);
        report->message[99] = 0;
    }

    png_longjmp(png_ptr, 1);
    __debugbreak();
    __assume(0);
}
}   // namespace ns_Scaleform_Render_PNG_png_error_handler

// @f4 0x142422710  Scaleform/render/imagefiles/PNG_ImageReader.cpp:69
namespace ns_Scaleform_Render_PNG_png_read_data {
class File {
public:
    virtual void Unk00();
    virtual void GetFilePath();
    virtual void IsValid();
    virtual void IsWritable();
    virtual void Tell();
    virtual void LTell();
    virtual void GetLength();
    virtual void LGetLength();
    virtual void GetErrorCode();
    virtual void Write();
    virtual int32_t Read(void* buffer, uint32_t size);
};

struct StreamReader;
File* png_get_io_ptr(StreamReader* reader);
__declspec(noreturn) void png_error(StreamReader* reader, const char* message);

// Reads exactly size bytes or fails.
void Scaleform_Render_PNG_png_read_data(StreamReader* png_ptr, void* data, size_t length) {
    int32_t read = png_get_io_ptr(png_ptr)->Read(data, static_cast<uint32_t>(length));
    if (read < 0 || static_cast<size_t>(read) != length) {
        png_error(png_ptr, "Read Error.");
    }
}
}   // namespace ns_Scaleform_Render_PNG_png_read_data

// @f4 0x142422770  Scaleform/render/imagefiles/PNG_ImageReader.cpp:533
namespace ns_Scaleform_Render_PNG_png_write_data {
// src: PC_PDB_2019 0x142422770

extern const char str_Write_Error[];
void* png_get_io_ptr(void* self);
__declspec(noreturn) void png_error(void* self, const char* message);

// Scaleform::Render::PNG::png_write_data
void Scaleform_Render_PNG_png_write_data(void* png_ptr, const void* data, size_t length)
{
    void* stream = png_get_io_ptr(png_ptr);
    void** vtbl = *(void***)stream;
    int written = ((int (*)(void*, const void*, int))vtbl[9])(stream, data, (int)length);
    if (written < 0 || (size_t)(long long)written != length) {
        png_error(png_ptr, str_Write_Error);
    }
}
}   // namespace ns_Scaleform_Render_PNG_png_write_data

// @f4 0x142b37e20  Scaleform/render/imagefiles/PNG_ImageReader.cpp:527
namespace ns_init_Scaleform_Render_PNG_FileReader_Instance {
void atexit_Scaleform_Render_PNG_FileReader_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_PNG_FileReader_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_PNG_FileReader_Instance);
}
}   // namespace ns_init_Scaleform_Render_PNG_FileReader_Instance

// @f4 0x142b37e30  Scaleform/render/imagefiles/PNG_ImageReader.cpp:635
void atexit_Scaleform_Render_PNG_FileWriter_Instance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_PNG_FileWriter_Instance()
{
    atexit_atonexit(atexit_Scaleform_Render_PNG_FileWriter_Instance);
}

// @f4 0x142c01bb0
namespace ns_atexit_Scaleform_Render_PNG_FileReader_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_ImageFileHandler_vftable;
extern void* Scaleform_Render_PNG_FileReader_Instance;

void atexit_Scaleform_Render_PNG_FileReader_Instance()
{
    Scaleform_Render_PNG_FileReader_Instance = &Scaleform_Render_ImageFileHandler_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_PNG_FileReader_Instance

// @f4 0x142c01bc0
namespace ns_atexit_Scaleform_Render_PNG_FileWriter_Instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_ImageFileHandler_vftable;
extern void* Scaleform_Render_PNG_FileWriter_Instance;

void atexit_Scaleform_Render_PNG_FileWriter_Instance()
{
    Scaleform_Render_PNG_FileWriter_Instance = &Scaleform_Render_ImageFileHandler_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_PNG_FileWriter_Instance
