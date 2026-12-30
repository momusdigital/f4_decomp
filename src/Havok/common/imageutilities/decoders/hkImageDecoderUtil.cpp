// Functions of Havok/common/imageutilities/decoders/hkImageDecoderUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141fffff0  Havok/common/imageutilities/decoders/hkImageDecoderUtil.cpp:17
struct hkStringBuf {
    void* m_string_m_data;
    uint32_t m_string_m_size;
    int32_t m_string_m_capacityAndFlags;
};

struct Context {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    hkStringBuf inner;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
};

struct Token {
    uint8_t present;
};

struct Output {
    uint64_t unk00;
};

struct DispatchTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void (*unk20)(void* self, void* item, int32_t index);
};

struct Global {
    DispatchTable* table;
};

extern uint8_t str_tga;
extern Global hkContainerTempAllocator_s_alloc;

extern "C" void hkIstream_ctor_char(Context* context, void* input);
extern "C" Token* hkIstream_isOk(Context* context, Output* output);
extern "C" void hkStringBuf_ctor_char(hkStringBuf* inner, void* input);
extern "C" void hkStringBuf_lowerCase(hkStringBuf* inner);
extern "C" int hkStringBuf_endsWith(hkStringBuf* inner, void* data);
extern "C" void* hkTgaImageDecoder_load(Context* context);
extern "C" void hkIstream_dtor(Context* context);

void* hkImageDecoderUtil_loadFromFile(void* fileName)
{
    Context is;
    Output output;
    void* result;

    hkIstream_ctor_char(&is, fileName);
    Token* token = hkIstream_isOk(&is, &output);
    result = 0;
    if (token->present != 0) {
        hkStringBuf_ctor_char(&is.inner, fileName);
        hkStringBuf_lowerCase(&is.inner);
        if (hkStringBuf_endsWith(&is.inner, &str_tga))
            result = hkTgaImageDecoder_load(&is);

        int32_t index = is.inner.m_string_m_capacityAndFlags;
        is.inner.m_string_m_size = 0;
        if (index >= 0)
            hkContainerTempAllocator_s_alloc.table->unk20(&hkContainerTempAllocator_s_alloc, is.inner.m_string_m_data, index & 0x3fffffff);
        is.inner.m_string_m_data = 0;
        is.inner.m_string_m_capacityAndFlags = 0x80000000;
    }
    hkIstream_dtor(&is);
    return result;
}
