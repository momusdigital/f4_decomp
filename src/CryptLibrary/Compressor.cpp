// Functions of CryptLibrary/Compressor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <chrono>
#include <memory>
#include <new>
#include <utility>
#include <vector>
#include <algorithm>
#include <assert.h>
#include <string.h>

// @f4 0x14264af60
namespace ns_CryptLibrary_Compressor_Compress {
namespace CryptLibrary {
struct DeflateStream {
  void *nextIn;
  unsigned availIn, totalIn;
  void *nextOut;
  unsigned availOut;
};
struct CompressorStream {
  void *input;
  size_t inputSize;
  unsigned char *output;
  size_t outputSize;
  bool ownsOutput;
  int level, windowBits;
  DeflateStream *state;
};
enum ECompressorErrorCode {
  Success,
  InvalidInput,
  OutOfMemory = 3,
  CompressionFailed
};
class Compressor {
public:
  static ECompressorErrorCode Compress(CompressorStream &stream);
};
} // namespace CryptLibrary
namespace CryptLibrary {
namespace CryptLibrary_ScopedBuffer_ctor {
class Base {
public:
  void *data;
  size_t size;
  Base();
};
} // namespace CryptLibrary_ScopedBuffer_ctor
namespace CryptLibrary_ScopedBuffer_dtor {
class Derived : public CryptLibrary_ScopedBuffer_ctor::Base {
public:
  using CryptLibrary_ScopedBuffer_ctor::Base::Base;
  ~Derived();
};
} // namespace CryptLibrary_ScopedBuffer_dtor
typedef CryptLibrary_ScopedBuffer_dtor::Derived ScopedBuffer;
} // namespace CryptLibrary
using namespace CryptLibrary;
extern ECompressorErrorCode CryptLibrary_CompressorStream_SetDeflateMode(CompressorStream *);
extern int deflate_2(DeflateStream *, int);
extern bool CryptLibrary_ScopedBuffer_Allocate(ScopedBuffer *, size_t);
extern void *CryptLibrary_ScopedBuffer_Get(ScopedBuffer *);
extern size_t CryptLibrary_ScopedBuffer_Size(ScopedBuffer *);
extern void CryptLibrary_CryptLogger_Log(const char *, ...);
extern void *(*CryptLibrary_CryptLibrary_sAllocator)(size_t);
extern void (*CryptLibrary_Hasher_256_dtor_data)(void *);
extern int CryptLibrary_Compressor_Compress_data, CryptLibrary_Compressor_Compress_data_2, CryptLibrary_Compressor_sConfig;
extern char str_Error_s_u_s_Out_of_memory_size_u_bytes[], str_src_Compressor_Compressor_cpp[], str_CryptLibrary_Compressor_Compress[], str_Debug_Compression_from_size_zu_zu_bytes;
extern wchar_t str_src_Compressor_Compressor_cpp_2[], str_BufferListIndex_MAX_SCOPED_BUF[];
// src: PDB 1.10.155
ECompressorErrorCode Compressor::Compress(CompressorStream &stream) {
  if (!stream.input || !stream.inputSize)
    return InvalidInput;
  DeflateStream *state = stream.state;
  stream.level =
      stream.level == -1 ? -1 : std::max(0, std::min(9, stream.level));
  stream.windowBits =
      stream.windowBits == -1
          ? CryptLibrary_Compressor_sConfig
          : std::max(CryptLibrary_Compressor_Compress_data, std::min(CryptLibrary_Compressor_Compress_data_2, stream.windowBits));
  ECompressorErrorCode result = CryptLibrary_CompressorStream_SetDeflateMode(&stream);
  if (result != Success)
    return result;
  const unsigned capacity = 32 * 1024 * 1024;
  state->nextIn = stream.input;
  state->availIn = static_cast<unsigned>(stream.inputSize);
  state->availOut = capacity;
  void *output = CryptLibrary_CryptLibrary_sAllocator(capacity);
  if (!output) {
    CryptLibrary_CryptLogger_Log(str_Error_s_u_s_Out_of_memory_size_u_bytes, str_src_Compressor_Compressor_cpp, 245, str_CryptLibrary_Compressor_Compress, capacity);
    return OutOfMemory;
  }
  stream.outputSize = 0;
  ScopedBuffer chunks[10];
  unsigned count = 0;
  do {
    state->availOut = capacity;
    state->nextOut = output;
    unsigned int status = deflate_2(state, 4);
    if (status != 0 && status != 1 && status != -5)
      return CompressionFailed;
    {
      auto t1 = state->availOut;
      unsigned size = capacity - t1;
      stream.outputSize += size;
      if (count >= 10) {
        _wassert(str_BufferListIndex_MAX_SCOPED_BUF, str_src_Compressor_Compressor_cpp_2, 269);
        return CompressionFailed;
      }
      if (!CryptLibrary_ScopedBuffer_Allocate(&chunks[count], size))
        return OutOfMemory;
      memcpy_s(CryptLibrary_ScopedBuffer_Get(&chunks[count]), size, output, size);
    }
    ++count;
  } while (!state->availOut);
  stream.output =
      static_cast<unsigned char *>(CryptLibrary_CryptLibrary_sAllocator(stream.outputSize));
  stream.ownsOutput = true;
  if (stream.output) {
    size_t offset = 0;
    for (size_t i = 0; i < count; i += 1) {
      ScopedBuffer &chunk = chunks[i];
      memcpy_s(stream.output + offset, CryptLibrary_ScopedBuffer_Size(&chunk),
               CryptLibrary_ScopedBuffer_Get(&chunk), CryptLibrary_ScopedBuffer_Size(&chunk));
      offset += CryptLibrary_ScopedBuffer_Size(&chunk);
    }
    CryptLibrary_CryptLogger_Log((&str_Debug_Compression_from_size_zu_zu_bytes), stream.inputSize, offset,
                  (1.0f - static_cast<float>(offset) / stream.inputSize) *
                      100.0f);
    CryptLibrary_Hasher_256_dtor_data(output);
  } else
    return OutOfMemory;
  return Success;
}
}   // namespace ns_CryptLibrary_Compressor_Compress
