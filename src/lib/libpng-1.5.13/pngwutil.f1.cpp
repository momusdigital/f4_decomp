// Functions of lib/libpng-1.5.13/pngwutil in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14247ecd0
struct Stream
{
    void png_reset_crc() throw();
    void png_calculate_crc(const void* data, uint32_t size) throw();
    void png_write_data(const void* data, uint32_t size) throw();
    void Write(uint32_t a, uint32_t b);

    char pad00[0x210];
    uint32_t value;             // 0x210
    char pad214[0x4b0 - 0x214];
    uint32_t state;             // 0x4b0
};

void png_write_chunk_header(Stream* s, uint32_t a, uint32_t b)
{
    if (!s)
        return;
    uint8_t buf[8];
    buf[0] = (uint8_t)(b >> 24);
    buf[1] = (uint8_t)(b >> 16);
    buf[2] = (uint8_t)(b >> 8);
    buf[3] = (uint8_t)b;
    buf[4] = (uint8_t)(a >> 24);
    buf[5] = (uint8_t)(a >> 16);
    buf[6] = (uint8_t)(a >> 8);
    buf[7] = (uint8_t)a;
    s->state = 0x22;
    s->png_write_data(buf, 8);
    s->value = a;
    s->png_reset_crc();
    s->png_calculate_crc(buf + 4, 4);
    s->state = 0x42;
}

// @f4 0x14247ef60
// The deflate stream the game passes to zlib's deflateInit2_/deflateEnd.  The
// stream size the game records is 0x58 (z_stream on Win64).
struct ZStream {
    void* nextIn;
    uint32_t availIn;
    uint32_t totalIn;
    void* nextOut;
    uint32_t availOut;
    uint32_t totalOut;
    char* msg;
    void* state;
    void* (*zalloc)(void*, uint32_t, uint32_t);
    void (*zfree)(void*, void*);
    void* opaque;
    int32_t dataType;
    uint32_t adler;
    uint32_t reserved;
};

// The compressor object: a deflate stream followed by its configuration.
struct DeflateCompressor {
    char before[0x160];
    ZStream stream;
    char gap[0xc];
    uint32_t state;
    int32_t idatLevel;
    int32_t idatMethod;
    int32_t idatWindowBits;
    int32_t idatMemLevel;
    int32_t idatStrategy;
    int32_t textLevel;
    int32_t textMethod;
    int32_t textWindowBits;
    int32_t textMemLevel;
    int32_t textStrategy;
};

int deflateEnd_2(ZStream* stream);
int deflateInit2_2(ZStream* stream, int level, int method, int windowBits, int memLevel, int strategy, const char* version, int streamSize);
char* png_safecat(char* buffer, size_t capacity, char* end, const char* text);
void __declspec(noreturn) png_error(DeflateCompressor* compressor, const char* message);
extern const char str_end[];
namespace alt {
void png_error(DeflateCompressor*, const char*);
}

void png_zlib_claim(DeflateCompressor* compressor, int mode) {
    const uint32_t state = compressor->state;
    if (state & 4)
        png_error(compressor, "zstream already in use (internal error)");

    int result = 0;
    const char* context;
    if (state != static_cast<uint32_t>(mode)) {
        if (state != 0) {
            result = deflateEnd_2(&compressor->stream);
            context = str_end;
            compressor->state = 0;
        }
        if (result == 0) {
            switch ((unsigned)mode) {
            case 1:
                result = deflateInit2_2(&compressor->stream, compressor->idatLevel, compressor->idatMethod, compressor->idatWindowBits,
                                       compressor->idatMemLevel, compressor->idatStrategy, "1.2.7", 0x58);
                context = "IDAT";
                break;
            case 2:
                result = deflateInit2_2(&compressor->stream, compressor->textLevel, compressor->textMethod, compressor->textWindowBits,
                                       compressor->textMemLevel, compressor->textStrategy, "1.2.7", 0x58);
                context = "text";
                break;
            default:
                alt::png_error(compressor, "invalid zlib state");
                __assume(0);
            }
        }
        if (result == 0) {
            compressor->state = mode;
        } else {
        char message[0x40];
        char* end = png_safecat(message, sizeof(message), 0, "zlib failed to initialize compressor (");
        end = png_safecat(message, sizeof(message), end, context);
        switch (result) {
        case -6:
            end = png_safecat(message, sizeof(message), end, ") version error");
            break;
        case -4:
            end = png_safecat(message, sizeof(message), end, ") memory error");
            break;
        case -2:
            end = png_safecat(message, sizeof(message), end, ") stream error");
            break;
        default:
            end = png_safecat(message, sizeof(message), end, ") unknown error");
            break;
        }
        alt::png_error(compressor, message);
        __assume(0);
        }
    }
    compressor->state |= 4;
}
