// Functions of lib/libpng-1.5.13/pngwutil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <type_traits>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14247ec00
struct Color
{
    uint8_t blue;
    uint8_t green;
    uint8_t red;
    uint8_t alpha;
};

void png_save_uint_32(Color* color, uint32_t value)
{
    color->blue = static_cast<uint8_t>(value >> 24);
    color->green = static_cast<uint8_t>(value >> 16);
    color->red = static_cast<uint8_t>(value >> 8);
    color->alpha = static_cast<uint8_t>(value);
}

// @f4 0x14247ec20
// Writes a 32-bit value into four bytes, most significant byte first.
void png_save_int_32(unsigned char* bytes, int value)
{
    bytes[0] = (unsigned char)(value >> 24);
    bytes[1] = (unsigned char)(value >> 16);
    bytes[2] = (unsigned char)(value >> 8);
    bytes[3] = (unsigned char)value;
}

// @f4 0x14247ec40
void png_save_uint_16(uint8_t* buf, unsigned int i) { buf[0] = (uint8_t)((i >> 8) & 0xff); buf[1] = (uint8_t)(i & 0xff); }

// @f4 0x14247edd0
void png_calculate_crc(void*, void*, void*);
void png_write_data();

void png_write_chunk_data(void* object, void* object2, void* object3)
{
    if (object != 0) {
        if (object2 != 0) {
            if (object3 != 0) {
                png_write_data();
                png_calculate_crc(object, object2, object3);
            }
        }
    }
}

// @f4 0x14247ee20
namespace ns_png_write_chunk_end {
void png_write_data(void* target, uint8_t* bytes, int count);

struct Node
{
    uint8_t unk000[0x254];
    uint32_t value;
    uint8_t unk258[0x4b0 - 0x258];
    uint32_t state;
};

void png_write_chunk_end(Node* node)
{
    if (node == 0)
        return;

    uint8_t bytes[4];
    uint32_t shifted = node->value;

    node->state = 0x82;

    bytes[0] = (uint8_t)(shifted >> 24);
    bytes[1] = (uint8_t)(shifted >> 16);
    bytes[2] = (uint8_t)(shifted >> 8);
    bytes[3] = (uint8_t)shifted;

    png_write_data(node, bytes, 4);
}
}   // namespace ns_png_write_chunk_end

// @f4 0x14247ee70
namespace ns_png_write_complete_chunk {
struct PngState
{
    uint8_t unk000[0x254];
    uint32_t unk254;
    uint8_t unk258[0x258];
    uint32_t unk4b0;
};

extern char str_length_exceeds_PNG_maxima[];

void png_error(void* context, const char* message);
void png_write_chunk_header(void* context, void* data, uint32_t length);
void png_write_data(void* context, const void* data, uint64_t length);
void png_calculate_crc(void* context, const void* data, uint64_t length);

void png_write_complete_chunk(PngState* context, void* data, const void* extra, uint64_t length)
{
    if (context == 0)
        return;

    if (length > 0xFFFFFFFFull) {
        png_error(context, str_length_exceeds_PNG_maxima);
        __debugbreak();
        __assume(0);
    }

    png_write_chunk_header(context, data, (uint32_t)length);

    if (extra != 0 && length != 0) {
        png_write_data(context, extra, length);
        png_calculate_crc(context, extra, length);
    }

    uint32_t value = context->unk254;
    uint8_t bytes[4];
    bytes[0] = (uint8_t)(value >> 24);
    bytes[1] = (uint8_t)(value >> 16);
    bytes[2] = (uint8_t)(value >> 8);
    bytes[3] = (uint8_t)value;
    context->unk4b0 = 0x82;
    png_write_data(context, bytes, 4);
}
}   // namespace ns_png_write_complete_chunk

// @f4 0x14247ef30
uint64_t png_write_complete_chunk(uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t png_write_chunk(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arg2 + 0x3);
    return png_write_complete_chunk(arg1, (static_cast<uint32_t>(value4) | (((((static_cast<uint32_t>(value2) << 8) | static_cast<uint32_t>(value1)) << 8) | static_cast<uint32_t>(value3)) << 8)), arg3, arg4);
}

// @f4 0x14247fd40
namespace ns_png_write_IDAT {

// src: reasoned (libpng png_write_IDAT, unnamed in the pack)
struct png_struct_def {
    char pad0[0x154];
    unsigned int mode;
    char pad1[0x170 - 0x158];
    unsigned char* next_out;
    unsigned int avail_out;
    char pad3[0x1b8 - 0x17c];
    unsigned char* zbuf;
    unsigned int zbuf_size;
    char pad4[0x1f0 - 0x1c4];
    unsigned int width;
    unsigned int height;
    char pad5[0x26c - 0x1f8];
    unsigned char interlaced;
    char pad6[3];
    unsigned char bit_depth;
    char pad7[2];
    unsigned char channels;
    char pad8[0x468 - 0x274];
    unsigned char compression_type;
};
extern "C" {
void png_write_complete_chunk(png_struct_def* png_ptr, unsigned int name, unsigned char* data, unsigned __int64 length);
__declspec(noreturn) void png_error(png_struct_def* png_ptr, const char* message);

void png_write_IDAT(png_struct_def* png_ptr, unsigned char* data, unsigned __int64 length)
{
    if (!(png_ptr->mode & 4) && png_ptr->compression_type == 0) {
        unsigned int z_cmf = data[0];
        unsigned int first = z_cmf;
        if ((z_cmf & 0x0f) == 8 && (z_cmf & 0xf0) <= 0x70) {
            if (length >= 2 && png_ptr->height < 16384 && png_ptr->width < 16384) {
                unsigned int size = png_ptr->height * ((png_ptr->width * png_ptr->channels * png_ptr->bit_depth + 15) >> 3);
                if (png_ptr->interlaced)
                    size += ((png_ptr->bit_depth < 8) ? 12 : 6) * ((png_ptr->height + 7) >> 3);
                unsigned int z_cinfo = z_cmf >> 4;
                unsigned int half = 1 << (z_cinfo + 7);
                while (size <= half && half >= 256) {
                    z_cinfo--;
                    half >>= 1;
                }
                z_cmf = (z_cinfo << 4) | 8;
                if (first != z_cmf) {
                    data[0] = (unsigned char)z_cmf;
                    unsigned int tmp = data[1] & 0xe0;
                    tmp += 0x1f - ((z_cmf << 8) + tmp) % 0x1f;
                    data[1] = (unsigned char)tmp;
                }
            }
        } else {
            png_error(png_ptr, "Invalid zlib compression method or flags in IDAT");
            __assume(0);
        }
    }
    png_write_complete_chunk(png_ptr, 0x49444154, data, length);
    png_ptr->mode |= 4;
    png_ptr->next_out = png_ptr->zbuf;
    png_ptr->avail_out = png_ptr->zbuf_size;
}
}
}   // namespace ns_png_write_IDAT

// @f4 0x14247fec0
namespace ns_png_write_IEND {
// Writes an 8-byte PNG chunk header: the big-endian length then the type.  src: reasoned name
extern "C" void png_write_chunk_header(void* writer, uint32_t type, uint32_t length);

// Writes a block of bytes through the writer's callback.  src: reasoned name
extern "C" void png_write_data(void* writer, const void* data, uint32_t size);

// The PNG chunk writer: the output callback and the stream state.  src: reasoned name
struct PngWriter {
    char pad120[0x120];
    void* writeFunction;  // +0x120
    char pad128[0x154 - 0x128];
    uint32_t flags;       // +0x154
    char pad158[0x254 - 0x158];
    uint32_t crc;         // +0x254
    char pad258[0x4b0 - 0x258];
    uint32_t state;       // +0x4b0
};

// Ends the PNG stream: the IEND chunk header, then the CRC, then the finished state.
void png_write_IEND(PngWriter* self)
{
    if (self) {
        png_write_chunk_header(self, 0x49454e44, 0);

        uint32_t crc = self->crc;
        uint8_t bytes[4];
        bytes[0] = (uint8_t)(crc >> 24);
        bytes[1] = (uint8_t)(crc >> 16);
        bytes[2] = (uint8_t)(crc >> 8);
        bytes[3] = (uint8_t)crc;

        self->state = 0x82;
        png_write_data(self, bytes, 4);
    }
    self->flags |= 0x10;
}
}   // namespace ns_png_write_IEND

// @f4 0x14247ff40
namespace ns_png_write_gAMA_fixed {
struct png_struct
{
    char pad[0x254];
    uint32_t crc;           // 0x254
    char pad2[0x4b0 - 0x258];
    uint32_t mode;          // 0x4b0
};

void png_write_chunk_header(png_struct* png, uint32_t name, uint32_t length);
void png_write_data(png_struct* png, const uint8_t* data, uint32_t length);
void png_calculate_crc(png_struct* png, const uint8_t* data, uint32_t length);

static void save_uint_32(uint8_t* buf, uint32_t i)
{
    buf[0] = (uint8_t)(i >> 24);
    buf[1] = (uint8_t)(i >> 16);
    buf[2] = (uint8_t)(i >> 8);
    buf[3] = (uint8_t)i;
}

void png_write_gAMA_fixed(png_struct* png, uint32_t gamma)
{
    uint8_t buf[4];
    save_uint_32(buf, gamma);
    if (png == 0)
        return;
    png_write_chunk_header(png, 0x67414d41, 4);
    png_write_data(png, buf, 4);
    png_calculate_crc(png, buf, 4);
    uint8_t crcBuf[4];
    save_uint_32(crcBuf, png->crc);
    png->mode = 0x82;
    png_write_data(png, crcBuf, 4);
}
}   // namespace ns_png_write_gAMA_fixed

// @f4 0x14247fff0
namespace ns_png_write_sRGB {
struct ImageEntry;

// The chunk helpers and the error logger; they live in other units.
void png_write_chunk_header(ImageEntry* self, uint32_t chunkType, uint32_t size);
void png_write_data(ImageEntry* self, void* data, uint32_t size);
void png_calculate_crc(ImageEntry* self, void* data, uint32_t size);
void png_warning(ImageEntry* self, const char* message);

// An image entry holding the background color and a running CRC field.
struct ImageEntry {
    uint8_t pad00[0x254];  // +0x00
    uint32_t backgroundColor;  // +0x254
    uint8_t pad258[0x258]; // +0x258
    uint32_t crc;          // +0x4b0

    void LogError(const char* message)
    {
        png_warning(this, message);
    }
};

// Writes the sRGB chunk: validates the rendering intent, writes the chunk header and the intent
// byte, updates the CRC, writes the background color in big-endian order, and records the CRC.
void png_write_sRGB(ImageEntry* entry, int intent)
{
    if (intent >= 4) {
        entry->LogError("Invalid sRGB rendering intent specified");
    }
    uint8_t intentByte = (uint8_t)intent;
    if (entry) {
        png_write_chunk_header(entry, 0x73524742, 1);
        png_write_data(entry, &intentByte, 1);
        png_calculate_crc(entry, &intentByte, 1);
        uint32_t color = entry->backgroundColor;
        uint8_t colorBytes[4];
        entry->crc = 0x82;
        colorBytes[0] = (uint8_t)(color >> 24);
        colorBytes[1] = (uint8_t)(color >> 16);
        colorBytes[2] = (uint8_t)(color >> 8);
        colorBytes[3] = (uint8_t)color;
        png_write_data(entry, colorBytes, 4);
    }
}
}   // namespace ns_png_write_sRGB

// @f4 0x1424800a0
namespace ns_png_write_sBIT {
// Stand-ins for the PNG writer's opaque state and per-channel sample depths.
struct png_struct_def
{
    unsigned char reserved[0x271];  // state before the user's image bit depth
    unsigned char usr_bit_depth;    // 0x271
};

struct png_color_8
{
    unsigned char red;    // 0x0
    unsigned char green;  // 0x1
    unsigned char blue;   // 0x2
    unsigned char gray;   // 0x3
    unsigned char alpha;  // 0x4
};

void png_warning(png_struct_def* png_ptr, const char* message);
void png_write_complete_chunk(png_struct_def* png_ptr, unsigned int chunk_name,
                   const unsigned char* data, size_t size);

// Writes the sBIT chunk describing the significant bits of each sample.
// src: reasoned name, writes the PNG sBIT chunk (warning string "Invalid sBIT depth specified")
void png_write_sBIT(png_struct_def* png_ptr, const png_color_8* sbit, int color_type)
{
    unsigned char buf[4];
    size_t size;

    if ((color_type & 2) != 0)
    {
        unsigned char maxbits = color_type == 3 ? 8 : png_ptr->usr_bit_depth;

        if (sbit->red == 0 || sbit->red > maxbits ||
            sbit->green == 0 || sbit->green > maxbits ||
            sbit->blue == 0 || sbit->blue > maxbits)
        {
            png_warning(png_ptr, "Invalid sBIT depth specified");
            return;
        }

        buf[0] = sbit->red;
        buf[1] = sbit->green;
        buf[2] = sbit->blue;
        size = 3;
    }
    else
    {
        if (sbit->gray == 0 || sbit->gray > png_ptr->usr_bit_depth)
        {
            png_warning(png_ptr, "Invalid sBIT depth specified");
            return;
        }

        buf[0] = sbit->gray;
        size = 1;
    }

    if ((color_type & 4) != 0)
    {
        if (sbit->alpha == 0 || sbit->alpha > png_ptr->usr_bit_depth)
        {
            png_warning(png_ptr, "Invalid sBIT depth specified");
            return;
        }

        buf[size++] = sbit->alpha;
    }

    png_write_complete_chunk(png_ptr, 0x73424954, buf, size);
}
}   // namespace ns_png_write_sBIT

// @f4 0x142481d50
namespace ns_png_write_filtered_row {
// src: reasoned (libpng png_compress_IDAT, unnamed in the pack)
struct png_struct_def {
    char pad0[0x160];
    const unsigned char* next_in;
    unsigned int avail_in;
    char pad1[0x178 - 0x16c];
    unsigned int avail_out;
    char pad2[0x180 - 0x17c];
    const char* msg;
    char pad3[0x1b8 - 0x188];
    unsigned char* zbuf;
    unsigned int zbuf_size;
    char pad4[0x218 - 0x1c4];
    void* a;
    void* b;
    char pad5[0x2a8 - 0x228];
    unsigned int flush_dist;
    unsigned int flush_rows;
};
extern "C" {
int deflate(void* strm, int flush);
void png_write_IDAT(png_struct_def* png_ptr, unsigned char* data, unsigned int len);
void png_write_finish_row(png_struct_def* png_ptr);
void png_write_flush(png_struct_def* png_ptr);
__declspec(noreturn) void png_error(png_struct_def* png_ptr, const char* message);

void png_write_filtered_row(png_struct_def* png_ptr, const unsigned char* data, unsigned __int64 length)
{
    png_ptr->next_in = data;
    png_ptr->avail_in = 0;
    do {
        if (png_ptr->avail_in == 0) {
            unsigned int avail = 0xffffffffu;
            if (length > avail) {
                png_ptr->avail_in = avail;
                length -= avail;
            } else {
                png_ptr->avail_in = (unsigned int)length;
                length = 0;
            }
        }
        int ret = deflate(&png_ptr->next_in, 0);
        if (ret != 0) {
            if (png_ptr->msg) png_error(png_ptr, png_ptr->msg);
            else png_error(png_ptr, "zlib error");
        }
        if (png_ptr->avail_out == 0)
            png_write_IDAT(png_ptr, png_ptr->zbuf, png_ptr->zbuf_size);
    } while (length != 0 || png_ptr->avail_in > 0);
    if (png_ptr->a) {
        void* t = png_ptr->b;
        png_ptr->b = png_ptr->a;
        png_ptr->a = t;
    }
    png_write_finish_row(png_ptr);
    unsigned int fd = png_ptr->flush_dist;
    png_ptr->flush_rows++;
    if (fd != 0 && png_ptr->flush_rows >= fd)
        png_write_flush(png_ptr);
}
}
}   // namespace ns_png_write_filtered_row
