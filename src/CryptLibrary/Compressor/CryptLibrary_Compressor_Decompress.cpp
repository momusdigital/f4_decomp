#include "f4_common.h"

#include <assert.h>
#include <intrin.h>
#include <string.h>

// zlib's stream state (zlib.h).
typedef struct z_stream_s {
    unsigned char* next_in;
    unsigned int avail_in;
    unsigned long total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    char* msg;
    struct internal_state* state;
    void* zalloc;
    void* zfree;
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
} z_stream;

extern "C" int inflate(z_stream* strm, int flush);

extern void* (*CryptLibrary_CryptLibrary_sAllocator)(unsigned __int64 auiSize);   // the library's allocator
extern void (*CryptLibrary_Hasher_256_dtor_data)(void* apBlock);               // the library's deallocator

void CryptLibrary_CryptLogger_Log(const char* apFormat, ...);   // the library's log

namespace CryptLibrary_ScopedBuffer_dtor {

// One owned heap block: its data and its size.
class LocalScopedBuffer {
public:
    ~LocalScopedBuffer();

    unsigned char* pData;
    unsigned __int64 uiSize;
};

}   // namespace CryptLibrary_ScopedBuffer_dtor

using CryptLibrary_ScopedBuffer_dtor::LocalScopedBuffer;

void CryptLibrary_ScopedBuffer_ctor(void* apBuffer);   // ScopedBuffer::ScopedBuffer
namespace Cleanup {
void CryptLibrary_ScopedBuffer_dtor(void* apBuffer);   // ScopedBuffer::~ScopedBuffer
}
bool CryptLibrary_ScopedBuffer_Allocate(LocalScopedBuffer* apBuffer, unsigned __int64 auiSize);   // ScopedBuffer::Allocate
unsigned char* CryptLibrary_ScopedBuffer_Get(LocalScopedBuffer* apBuffer);                   // ScopedBuffer::GetData
unsigned __int64 CryptLibrary_ScopedBuffer_Size(LocalScopedBuffer* apBuffer);                 // ScopedBuffer::GetSize
void eh_vector_constructor_iterator(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apConstructor)(void*), void (*apDestructor)(void*));   // eh vector constructor iterator

#define MAX_SCOPED_BUFFER_LIST 10

namespace CryptLibrary {

enum ECompressorErrorCode {
    COMPRESSOR_OK = 0,
    COMPRESSOR_OUT_OF_MEMORY = 3,
    COMPRESSOR_DECOMPRESS_ERROR = 4
};

// What is decompressed and where it goes.
struct CompressorStream {
    unsigned char* pInput;                  // 0x00
    unsigned __int64 uiInputSize;           // 0x08
    unsigned char* pOutput;                 // 0x10
    unsigned __int64 uiOutputSize;          // 0x18
    bool bOwnsOutput;                       // 0x20
    unsigned char m_21[0x30 - 0x21];
    z_stream* pZStream;                     // 0x30
};

class Compressor {
public:
    static ECompressorErrorCode Decompress(CompressorStream& arStream);
};

}   // namespace CryptLibrary

CryptLibrary::ECompressorErrorCode CryptLibrary_CompressorStream_SetInflateMode(CryptLibrary::CompressorStream* apStream);   // starts inflating the stream

namespace CryptLibrary {

static const unsigned int DECOMPRESS_BUFFER_SIZE = 32 * 1024 * 1024;

// src: string in executable 0x14264b2a0 (CryptLibrary::Compressor::Decompress)
ECompressorErrorCode Compressor::Decompress(CompressorStream& arStream)
{
    z_stream* pZStream = arStream.pZStream;
    pZStream->next_in = arStream.pInput;
    pZStream->avail_in = static_cast<unsigned int>(arStream.uiInputSize);
    ECompressorErrorCode eResult = CryptLibrary_CompressorStream_SetInflateMode(&arStream);
    if (eResult != COMPRESSOR_OK)
        return eResult;

    pZStream->avail_out = DECOMPRESS_BUFFER_SIZE;
    unsigned char* pBuffer = static_cast<unsigned char*>(CryptLibrary_CryptLibrary_sAllocator(DECOMPRESS_BUFFER_SIZE));
    if (!pBuffer) {
#line 337 "src\\Compressor\\Compressor.cpp"
        CryptLibrary_CryptLogger_Log("\nError: %s : %u : %s : Out of memory : size %u bytes \n", __FILE__, __LINE__, __FUNCTION__, DECOMPRESS_BUFFER_SIZE);
        return COMPRESSOR_OUT_OF_MEMORY;
    }

    LocalScopedBuffer kBufferList[MAX_SCOPED_BUFFER_LIST];
    eh_vector_constructor_iterator(kBufferList, sizeof(LocalScopedBuffer), MAX_SCOPED_BUFFER_LIST, CryptLibrary_ScopedBuffer_ctor, Cleanup::CryptLibrary_ScopedBuffer_dtor);
    __nop();
    arStream.uiOutputSize = 0;
    unsigned int BufferListIndex = 0;
    do {
        pZStream->avail_out = DECOMPRESS_BUFFER_SIZE;
        pZStream->next_out = pBuffer;
        int iStatus = inflate(pZStream, 0);
        if (static_cast<unsigned int>(iStatus) <= 1 || iStatus == -5) {
            unsigned __int64 uiProduced = DECOMPRESS_BUFFER_SIZE - pZStream->avail_out;
            if (uiProduced) {
                arStream.uiOutputSize += uiProduced;
                if (BufferListIndex >= MAX_SCOPED_BUFFER_LIST) {
#line 361 "src\\Compressor\\Compressor.cpp"
                    assert(BufferListIndex < MAX_SCOPED_BUFFER_LIST);
                    return COMPRESSOR_DECOMPRESS_ERROR;
                }
                LocalScopedBuffer* pScoped = &kBufferList[BufferListIndex];
                if (!CryptLibrary_ScopedBuffer_Allocate(pScoped, uiProduced))
                    return COMPRESSOR_OUT_OF_MEMORY;
                memcpy_s(CryptLibrary_ScopedBuffer_Get(pScoped), uiProduced, pBuffer, uiProduced);
                ++BufferListIndex;
            }
        } else {
            CryptLibrary_CryptLogger_Log("\n Error: Decompress Error : %u \n", iStatus);
            return COMPRESSOR_DECOMPRESS_ERROR;
        }
    } while (pZStream->avail_out == 0);

    arStream.pOutput = static_cast<unsigned char*>(CryptLibrary_CryptLibrary_sAllocator(arStream.uiOutputSize));
    arStream.bOwnsOutput = true;
    if (!arStream.pOutput)
        return COMPRESSOR_OUT_OF_MEMORY;

    unsigned __int64 uiOffset = 0;
    unsigned __int64 uiLeft = BufferListIndex;
    if (BufferListIndex) {
        LocalScopedBuffer* pScoped = kBufferList;
        do {
            memcpy_s(arStream.pOutput + uiOffset, CryptLibrary_ScopedBuffer_Size(pScoped), CryptLibrary_ScopedBuffer_Get(pScoped), CryptLibrary_ScopedBuffer_Size(pScoped));
            uiOffset += CryptLibrary_ScopedBuffer_Size(pScoped);
            ++pScoped;
        } while (--uiLeft);
    }

    float fRatio = static_cast<float>(arStream.uiInputSize) / static_cast<float>(uiOffset);
    CryptLibrary_CryptLogger_Log("\nDebug: Decompressed from size %zu  -> %zu bytes. Compressed space savings: %f \n", arStream.uiInputSize, uiOffset,
        (1.0f - fRatio) * 100.0f);
    CryptLibrary_Hasher_256_dtor_data(pBuffer);
    return COMPRESSOR_OK;
}

}   // namespace CryptLibrary
