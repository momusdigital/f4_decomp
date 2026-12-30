// Functions of lib/libpng-1.5.13/pngrutil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <setjmp.h>

// @f4 0x142479890
extern const char str_PNG_fixed_point_integer_out_of_range[];

void png_warning(void* context, const char* message);

int32_t png_get_fixed_point(void* context, const uint8_t* bytes)
{
    uint32_t value = (uint32_t)bytes[0];
    value = (value << 8) + bytes[1];
    value = (value << 8) + bytes[2];
    value = (value << 8) + bytes[3];

    if (value <= 0x7fffffff)
        return (int32_t)value;

    if (context != 0)
        png_warning(context, str_PNG_fixed_point_integer_out_of_range);
    return -1;
}

// @f4 0x142479a20
void png_calculate_crc(void*, void*, void*);
void png_read_data(void*);

void png_crc_read(void* object, void* object2, void* object3)
{
    if (object != 0) {
        png_read_data(object);
        png_calculate_crc(object, object2, object3);
    }
}

// @f4 0x142479a70
namespace ns_png_crc_error {
// png_crc_error  // src: PDB 1.10.155
// Consumes the four CRC bytes that follow a PNG chunk and reports whether they
// disagree with the running CRC. When the caller's CRC handling already covers
// the check for this chunk, the bytes are still read but never compared.

struct png_state  // layout is private to the PNG reader
{
    char pad_000[0x158];
    unsigned int flags;      // 0x158: CRC handling action bits  // src: reasoned
    char pad_15c[0x210 - 0x15c];
    unsigned int mode;       // 0x210: reader mode bits  // src: reasoned
    char pad_214[0x254 - 0x214];
    unsigned int crc;        // 0x254: running CRC of the current chunk  // src: reasoned
    char pad_258[0x4b0 - 0x258];
    unsigned int chunk_state;  // 0x4b0  // src: reasoned
};

void png_read_data(void* png_ptr, unsigned char* data, unsigned int length);  // png_read_data  // src: PDB 1.10.155

int png_crc_error(void* png)
{
    png_state* png_ptr = (png_state*)png;
    unsigned char crc_bytes[4];
    int compare = 1;  // default: crc error

    if ((png_ptr->mode & 0x20000000) != 0)
    {
        if ((png_ptr->flags & 0x300) == 0x300)
            compare = 0;
    }
    else
    {
        if ((png_ptr->flags & 0x800) != 0)
            compare = 0;
    }

    png_ptr->chunk_state = 0x81;
    png_read_data(png_ptr, crc_bytes, 4);

    if (compare != 0)
    {
        unsigned int crc = crc_bytes[0];
        crc = (crc << 8) + crc_bytes[1];
        crc = (crc << 8) + crc_bytes[2];
        crc = (crc << 8) + crc_bytes[3];
        return (crc != png_ptr->crc);
    }

    return 0;
}
}   // namespace ns_png_crc_error

// @f4 0x142479eb0
__declspec(noreturn) void png_chunk_error(void* context, const char* message);

// Characters between 'Z' and 'a' are punctuation, not letters.
static bool isGap(int c)
{
    if (c > 'Z')
        return c < 'a';
    return false;
}

// A chunk type is four ASCII letters, one per byte of the packed value.
void png_check_chunk_name(void* context, uint32_t chunkType)
{
    for (int i = 1; i <= 4; ++i) {
        int c = (unsigned char)chunkType;
        if ((unsigned)(c - 'A') > 57u || isGap(c))
            png_chunk_error(context, "invalid chunk type");
        chunkType >>= 8;
    }
}

// @f4 0x14247a8f0
typedef unsigned char png_byte;
typedef png_byte* png_bytep;
typedef const png_byte* png_const_bytep;
typedef uint32_t png_uint_32;
typedef size_t png_size_t;

typedef struct png_row_info_struct
{
    png_uint_32 width;
    png_size_t rowbytes;
    png_byte color_type;
    png_byte bit_depth;
    png_byte channels;
    png_byte pixel_depth;   // +0x13
} png_row_info, *png_row_infop;

// src: libpng 1.5.13 pngrutil.c
extern "C" void png_read_filter_row_up(png_row_infop row_info, png_bytep row, png_const_bytep prev_row)
{
    png_size_t i;
    png_size_t istop = row_info->rowbytes;
    png_bytep rp = row;
    png_const_bytep pp = prev_row;

    for (i = 0; i < istop; i++) {
        *rp = (png_byte)(((int)(*rp) + (int)(*pp++)) & 0xff);
        rp++;
    }
}

// @f4 0x14247aba0
extern uint8_t png_read_filter_row_data;
extern uint8_t png_read_filter_row_up_2;
extern uint8_t png_read_filter_row_data_2;
void png_read_filter_row_paeth_multibyte_pixel();
void png_read_filter_row_paeth_1byte_pixel();

struct Handler {
    uint8_t unk000[0x272];
    uint8_t mode;
    uint8_t unk273[0x4c0 - 0x273];
    void* handler1;
    void* handler2;
    void* handler3;
    void* handler4;
};

void png_read_filter_row(Handler* self, void* arg2, void* arg3, void* arg4, int index)
{
    if (self->handler1 == 0)
    {
        uint32_t aligned = (self->mode + 7) & 0xfffffff8;
        self->handler1 = &png_read_filter_row_data;
        self->handler2 = &png_read_filter_row_up_2;
        self->handler3 = &png_read_filter_row_data_2;
        self->handler4 = (aligned == 8) ? (void*)&png_read_filter_row_paeth_1byte_pixel : (void*)&png_read_filter_row_paeth_multibyte_pixel;
    }

    int slot = index;
    uint32_t check = (uint32_t)(slot - 1);
    if (check <= 3)
    {
        void** handlers = &self->handler1;
        typedef void (*HandlerFn)(void*, void*, void*);
        ((HandlerFn)handlers[slot - 1])(arg2, arg3, arg4);
    }
}

// @f4 0x14247b570
namespace ns_png_handle_IEND {
// png_handle_IEND: validate and process the IEND chunk // src: PDB 1.10.155

typedef struct png_struct png_struct;

__declspec(noreturn) void png_error(png_struct *png_ptr, const char *message);  // png_error
extern void png_warning(png_struct *png_ptr, const char *message);  // png_warning
extern int png_crc_finish(png_struct *png_ptr, unsigned int length);
extern const char str_No_image_in_file[];  // "No image in file"
extern const char str_Incorrect_IEND_chunk_length[];  // "Incorrect IEND chunk length"

int png_handle_IEND(png_struct *png_ptr, __int64 a2, unsigned int length)
{
    int flag_field = *(__int32 *)((__int64)png_ptr + 0x154);
    if ((flag_field & 1) && (flag_field & 4)) {
        *(__int32 *)((__int64)png_ptr + 0x154) = flag_field | 0x18;
        if (length != 0) {
            png_warning(png_ptr, str_Incorrect_IEND_chunk_length);
        }
        return png_crc_finish(png_ptr, length);
    }
    png_error(png_ptr, str_No_image_in_file);
}
}   // namespace ns_png_handle_IEND

// @f4 0x14247b790
namespace ns_png_handle_sBIT {
// src: PNG specification significant-bits channel names
struct PngSignificantBits
{
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t gray;
    uint8_t alpha;
};

// src: reasoned from the decoder state used by the chunk handler
struct PngReadState
{
    jmp_buf jumpBuffer;
    void (*longJump)(jmp_buf, int);
    void (*error)(PngReadState*, const char*);
    void (*warning)(PngReadState*, const char*);
    void* errorContext;
    void (*writeData)(PngReadState*, uint8_t*, size_t);
    void (*readData)(PngReadState*, uint8_t*, size_t);
    void* ioContext;
    void (*readTransform)(PngReadState*, void*, uint8_t*);
    void (*writeTransform)(PngReadState*, void*, uint8_t*);
    void* transformContext;
    uint8_t transformDepth;
    uint8_t transformChannels;
    uint32_t mode;

    uint32_t flags;
    uint32_t transformations;
    struct
    {
        const uint8_t* nextInput;
        uint32_t availableInput;
        uint32_t totalInput;
        uint8_t* nextOutput;
        uint32_t availableOutput;
        uint32_t totalOutput;
        const char* message;
        void* state;
        void* (*allocate)(void*, unsigned int, unsigned int);
        void (*free)(void*, void*);
        void* allocatorContext;
        int dataType;
        uint32_t checksum;
        uint32_t reserved;
    } zstream;
    uint8_t* compressionBuffer;
    size_t compressionBufferSize;
    int compressionLevel;
    int compressionMethod;
    int compressionWindowBits;
    int compressionMemoryLevel;
    int compressionStrategy;
    int activeCompressionLevel;
    int activeCompressionMethod;
    int activeCompressionWindowBits;
    int activeCompressionMemoryLevel;
    int activeCompressionStrategy;
    int textCompressionLevel;
    int textCompressionMethod;
    int textCompressionWindowBits;
    int textCompressionMemoryLevel;
    int textCompressionStrategy;
    uint32_t width;
    uint32_t height;
    uint32_t rowCount;
    uint32_t userWidth;
    size_t rowBytes;
    uint32_t interlacedWidth;
    uint32_t rowNumber;
    uint8_t* previousRow;
    uint8_t* row;
    uint8_t* subFilterRow;
    uint8_t* upFilterRow;
    uint8_t* averageFilterRow;
    uint8_t* paethFilterRow;
    uint32_t idatSize;
    uint32_t crc;
    uint8_t* palette;
    uint16_t paletteSize;
    uint16_t transparencyCount;
    uint8_t compressionType;
    uint8_t filterType;
    uint8_t interlaceType;
    uint8_t colorType;
    uint8_t bitDepth;
    uint8_t userBitDepth;
    uint8_t pixelDepth;
    uint8_t channels;

    // Other decoder state precedes the significant-bits record.
    uint32_t : 32;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    PngSignificantBits significantBits;
};

// src: reasoned from the image metadata validity check
struct PngImageInfo
{
    uint32_t width;
    uint32_t height;
    uint32_t valid;
};

static_assert(offsetof(PngReadState, mode) == 0x154, "PNG decoder mode");
static_assert(offsetof(PngReadState, colorType) == 0x26F, "PNG decoder color type");
static_assert(offsetof(PngReadState, channels) == 0x273, "PNG decoder channel count");
static_assert(offsetof(PngReadState, significantBits) == 0x2F0, "PNG decoder significant bits");

void png_warning(PngReadState* png, const char* message);
void png_error(PngReadState* png, const char* message);
void png_read_data(PngReadState* png, uint8_t* data, size_t length);
void png_calculate_crc(PngReadState* png, const uint8_t* data, size_t length);
int png_crc_finish(PngReadState* png, uint32_t skip);
void png_set_sBIT(void* png, void* info, const void* significantBits);

// src: reasoned from the sBIT chunk diagnostics and decoder behavior
void png_handle_sBIT(PngReadState* png, PngImageInfo* info, uint32_t length)
{
    // src: reasoned from the chunk ordering and metadata checks
    const uint32_t haveIHDR = 1;
    const uint32_t havePLTE = 2;
    const uint32_t haveIDAT = 4;
    const uint32_t validSBIT = 2;
    // src: PNG specification color types
    const uint8_t paletteColor = 3;
    const uint8_t colorMask = 2;
    const uint32_t mode = png->mode;
    uint8_t samples[4] = {0, 0, 0, 0};

    if (!(mode & haveIHDR))
    {
        png_error(png, "Missing IHDR before sBIT");
        __assume(0);
    }
    if (mode & haveIDAT)
    {
        png_warning(png, "Invalid sBIT after IDAT");
        png_crc_finish(png, length);
        return;
    }
    if (mode & havePLTE)
        png_warning(png, "Out of place sBIT chunk");

    if (info != NULL && (info->valid & validSBIT))
    {
        png_warning(png, "Duplicate sBIT chunk");
        png_crc_finish(png, length);
        return;
    }

    size_t sampleCount;
    if (png->colorType == paletteColor)
        sampleCount = 3;
    else
        sampleCount = png->channels;
    if (length != sampleCount || length > sizeof(samples))
    {
        png_warning(png, "Incorrect sBIT chunk length");
        png_crc_finish(png, length);
    }
    else
    {
        png_read_data(png, samples, sampleCount);
        png_calculate_crc(png, samples, sampleCount);
        if (png_crc_finish(png, 0))
            return;

        png->significantBits.red = samples[0];
        if (png->colorType & colorMask)
        {
            png->significantBits.green = samples[1];
            png->significantBits.blue = samples[2];
            png->significantBits.alpha = samples[3];
        }
        else
        {
            png->significantBits.gray = samples[0];
            png->significantBits.green = samples[0];
            png->significantBits.blue = samples[0];
            png->significantBits.alpha = samples[1];
        }
        png_set_sBIT(png, info, &png->significantBits);
    }
}
}   // namespace ns_png_handle_sBIT
