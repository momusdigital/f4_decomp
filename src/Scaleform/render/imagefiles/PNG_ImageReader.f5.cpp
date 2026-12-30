// Functions of Scaleform/render/imagefiles/PNG_ImageReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <setjmp.h>
#include <string.h>

// @f4 0x142422410  Scaleform/render/imagefiles/PNG_ImageReader.cpp:544
extern "C" {
void* png_create_write_struct(const char* user_png_ver, void* error_ptr, void* error_fn, void* warn_fn);
void Scaleform_Render_PNG_png_error_handler(void* png_ptr, const char* msg);
void Scaleform_Render_PNG_png_write_data(void* png_ptr, uint8_t* data, uint64_t length);

void longjmp_2(jmp_buf env, int val);

void* png_create_info_struct(void* png_ptr);
void png_set_write_fn(void* png_ptr, void* io_ptr, void* write_data_fn, void* output_flush_fn);
jmp_buf* png_set_longjmp_fn(void* png_ptr, void (*longjmp_fn)(jmp_buf, int), uint64_t jmp_buf_size);
void png_set_IHDR(
    void* png_ptr,
    void* info_ptr,
    uint32_t width,
    uint32_t height,
    int bit_depth,
    int color_type,
    int interlace_method,
    int compression_method,
    int filter_method);
void png_write_info(void* png_ptr, void* info_ptr);
void png_write_image(void* png_ptr, uint8_t** image);
void png_write_end(void* png_ptr, void* info_ptr);
}

namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void HeapSlot01();
    virtual void HeapSlot02();
    virtual void HeapSlot03();
    virtual void HeapSlot04();
    virtual void HeapSlot05();
    virtual void HeapSlot06();
    virtual void HeapSlot07();
    virtual void HeapSlot08();
    virtual void HeapSlot09();
    virtual void* Alloc(uint64_t size, void* info = NULL);
    virtual void HeapSlot11();
    virtual void Free(void* ptr);
};

class File {
public:
    virtual ~File();
    virtual const char* GetFilePath();
    virtual bool IsValid();
};

namespace Render {

enum ImageFormat {
    Image_None = 0,
    Image_R8G8B8A8 = 1,
    Image_B8G8R8A8 = 2,
    Image_R8G8B8 = 3,
    Image_B8G8R8 = 4
};

struct ImagePlane {
    uint32_t Width;
    uint32_t Height;
    uint64_t Pitch;
    uint64_t DataSize;
    uint8_t* pData;
};

class ImageData {
public:
    ImageFormat Format;
    uint32_t Use;
    uint8_t Flags;
    uint8_t LevelCount;
    uint16_t RawPlaneCount;
    ImagePlane* pPlanes;
    void* pPalette;
    ImagePlane Plane0;
};

struct ImageWriteArgs {
    int FileFormat;
};

namespace PNG {

struct Context {
    void* pPng;
    void* pInfo;
    uint32_t Width;
    uint32_t Height;
    int BitDepth;
    int ColorType;
    int InterlaceType;
    int CompressionType;
    char ErrorMessage[100];
    char FilePath[256];
};

class FileWriter {
public:
    virtual bool Write(File* file, const ImageData& imageData, const ImageWriteArgs* args) const;
};

}  // namespace PNG
}  // namespace Render
}  // namespace Scaleform

extern "C" {
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
}

// src: PC_PDB_2019 0x142422410
bool Scaleform::Render::PNG::FileWriter::Write(
    File* file,
    const ImageData& imageData,
    const ImageWriteArgs* args) const {
    if (!file || !file->IsValid()) {
        return false;
    }

    uint8_t** ppbRowPointers = NULL;
    Context context;
    strcpy_s(context.FilePath, sizeof(context.FilePath), file->GetFilePath());

    context.Width = imageData.pPlanes->Width;
    context.Height = imageData.pPlanes->Height;

    switch (imageData.Format) {
        case Image_R8G8B8A8:
        case Image_B8G8R8A8:
            context.ColorType = 6;
            break;
        case Image_R8G8B8:
        case Image_B8G8R8:
            context.ColorType = 2;
            break;
        default:
            return false;
    }

    context.BitDepth = 8;
    context.pPng = png_create_write_struct("1.5.13", &context, &Scaleform_Render_PNG_png_error_handler, NULL);
    if (!context.pPng) {
        return false;
    }

    context.pInfo = png_create_info_struct(context.pPng);
    if (!context.pInfo) {
        return false;
    }

    png_set_write_fn(context.pPng, file, &Scaleform_Render_PNG_png_write_data, NULL);

    if (setjmp(*png_set_longjmp_fn(context.pPng, longjmp_2, sizeof(jmp_buf)))) {
        return false;
    }

    png_set_IHDR(
        context.pPng,
        context.pInfo,
        imageData.pPlanes->Width,
        imageData.pPlanes->Height,
        context.BitDepth,
        context.ColorType,
        0,
        0,
        0);

    png_write_info(context.pPng, context.pInfo);

    if (setjmp(*png_set_longjmp_fn(context.pPng, longjmp_2, sizeof(jmp_buf)))) {
        if (ppbRowPointers) {
            Scaleform_Memory_pGlobalHeap->Free(ppbRowPointers);
        }
        return false;
    }

    ppbRowPointers = static_cast<uint8_t**>(
        Scaleform_Memory_pGlobalHeap->Alloc(static_cast<uint64_t>(imageData.pPlanes->Height) * sizeof(uint8_t*), NULL));

    for (uint32_t i = 0; i < context.Height; ++i) {
        ppbRowPointers[i] = imageData.pPlanes->pData + static_cast<uint64_t>(i) * imageData.pPlanes->Pitch;
    }

    png_write_image(context.pPng, ppbRowPointers);
    Scaleform_Memory_pGlobalHeap->Free(ppbRowPointers);

    if (setjmp(*png_set_longjmp_fn(context.pPng, longjmp_2, sizeof(jmp_buf)))) {
        return false;
    }

    png_write_end(context.pPng, NULL);
    return true;
}
