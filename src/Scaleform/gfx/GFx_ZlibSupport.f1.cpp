// Functions of Scaleform/gfx/GFx_ZlibSupport in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/z_stream_s.h"

// @f4 0x1422e56d0  Scaleform/gfx/GFx_ZlibSupport.cpp:43
// src: PC_PDB_2019 0x1422e56d0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts)


// zlib's decompressor entry points (C linkage, out of line in the game)
extern "C" int inflate(z_stream_s* strm, int flush);
extern "C" int inflateEnd(z_stream_s* strm);

namespace Scaleform
{
    class File;

    namespace GFx
    {
        class Stream;
        class ZlibSupport;

        template <class Owner>
        class LogBase;

        // src: PDB 1.10.155 (LogError)
        template <>
        class LogBase<Stream>
        {
        public:
            void LogError(const char* format, ...) const;
        };

        // src: PDB 1.10.155 (base, members, Tell, SetPosition, ReadToBuffer)
        class Stream : public LogBase<Stream>
        {
        public:
            // the file offset of the next byte to read: the buffer's start in the file plus the read position
            int Tell() { return FilePos - DataSize + Pos; }

            void SetPosition(int offset);
            int ReadToBuffer(unsigned char* dest, unsigned int count);

            uint8_t unknown000[0x4c];
            unsigned int Pos;
            unsigned int DataSize;
            unsigned int FilePos;
        };

        // src: PDB 1.10.155 (ZLib_InitStream)
        class ZLibFile
        {
            friend class ZlibSupport;

        private:
            static int ZLib_InitStream(z_stream_s* zstream, void* owner, void* outBuf, unsigned int outSize);
        };

        // src: PDB 1.10.155 (slots 0-2)
        class ZlibSupportBase
        {
        public:
            virtual ~ZlibSupportBase();
            virtual File* CreateZlibFile(File* in) = 0;
            virtual void InflateWrapper(Stream* pinStream, void* buffer, int bufferBytes) = 0;

            uint8_t unknown008[0x10];
        };

        // src: PDB 1.10.155 (base, slots 0-2)
        class ZlibSupport : public ZlibSupportBase
        {
        public:
            virtual ~ZlibSupport();
            virtual File* CreateZlibFile(File* in);
            virtual void InflateWrapper(Stream* pinStream, void* buffer, int bufferBytes);
        };

        void ZlibSupport::InflateWrapper(Stream* pinStream, void* buffer, int bufferBytes)
        {
            z_stream_s D_stream;
            int result = ZLibFile::ZLib_InitStream(&D_stream, this, buffer, bufferBytes);

            if (result != 0)
            {
                pinStream->LogError("GFx_InflateWrapper() inflateInit() returned %d", result);
                return;
            }

            unsigned char buff[32];

            // feed the decompressor small chunks until it reports the end of the data (1) or an error
            for (;;)
            {
                D_stream.next_in = &buff[0];
                D_stream.avail_in = pinStream->ReadToBuffer(buff, sizeof(buff));

                result = inflate(&D_stream, 2);
                if (result == 1)
                {
                    break;
                }
                if (result != 0)
                {
                    pinStream->LogError("GFx_InflateWrapper() Inflate() returned %d", result);
                    // give back the bytes read but not used
                    if (D_stream.avail_in > 0)
                    {
                        pinStream->SetPosition(pinStream->Tell() - D_stream.avail_in);
                    }
                    break;
                }
            }

            if (D_stream.avail_in > 0)
            {
                pinStream->SetPosition(pinStream->Tell() - D_stream.avail_in);
            }

            result = inflateEnd(&D_stream);
            if (result != 0)
            {
                pinStream->LogError("GFx_InflateWrapper() InflateEnd() return %d", result);
            }
        }
    }
}
