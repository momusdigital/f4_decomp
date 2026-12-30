#include "f4_common.h"

namespace BSSystemFileStreamer
{
    // src: PDB 1.10.155
    struct ID
    {
        unsigned int uiID;
    };
}

// src: PDB 1.10.155
class BSSystemFile
{
public:
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_INVALID_FILE = 1,
        EC_NOT_EXIST = 2,
        EC_ALREADY_EXISTS = 3,
        EC_INVALID_PATH = 4,
        EC_NO_PERMISSION = 5,
        EC_FAILED = 6
    };

    ErrorCode Write(const void* buffer, uint64_t bytes, uint64_t& written) const
    {
        const ErrorCode result = DoWrite(buffer, bytes, written);
        uiFlags = (uiFlags & ~EC_MASK) | static_cast<unsigned int>(result);
        return result;
    }

private:
    ErrorCode DoWrite(const void* buffer, uint64_t bytes, uint64_t& written) const;
    static const unsigned int EC_MASK = 0x7fffffffu;
    mutable unsigned int uiFlags;
    void* hFile;
};

namespace BSResource
{
    // src: PDB 1.10.155
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    namespace
    {
        // src: PDB 1.10.155
        struct LooseFileSBTraits
        {
            // src: PC_PDB_2019 0x141b87d50
            static ErrorCode Write(BSSystemFile& stream, const void* buffer, uint64_t bytes, uint64_t& written)
            {
                unsigned int result;
                switch (stream.Write(buffer, bytes, written))
                {
                case BSSystemFile::EC_NONE:
                    result = EC_NONE;
                    break;
                case BSSystemFile::EC_INVALID_FILE:
                    result = EC_FILE_ERROR;
                    break;
                case BSSystemFile::EC_NOT_EXIST:
                    result = EC_NOT_EXIST;
                    break;
                case BSSystemFile::EC_INVALID_PATH:
                    result = EC_INVALID_PATH;
                    break;
                default:
                    result = EC_FILE_ERROR;
                    break;
                }
                return static_cast<ErrorCode>(result);
            }

            BSSystemFileStreamer::ID PathID;
        };
    }

    // src: PC_PDB_2019 0x141b87da0
    template <class Traits>
    struct StreamBuffer : Traits
    {
        // src: PDB 1.10.155
        enum StateFlags
        {
            SF_LOCKED = 1,
            SF_WRITEABLE = 2
        };

        BSSystemFile& rStream;
        uint64_t uiStartPosInStream;
        uint64_t uiEndPosInStream;
        uint64_t uiPosInStream;
        unsigned int uiBufferSize;
        void* pBuffer;
        unsigned int uiFlags;

        ErrorCode LockAtWrite(void*& dest, uint64_t& available, uint64_t position);
        ErrorCode WriteAt(const void* apBuffer, uint64_t auiPosition, uint64_t auiBytes, uint64_t& auiWrite);
    };

    // src: PC_PDB_2019 0x141b87da0
    template <class Traits>
    ErrorCode StreamBuffer<Traits>::WriteAt(
        const void* apBuffer, uint64_t auiPosition, uint64_t auiBytes, uint64_t& auiWrite)
    {
        const char* source = static_cast<const char*>(apBuffer);
        uint64_t remaining = auiBytes;
        uint64_t uiwritten = 0;
        uint64_t uiwrite = 0;
        void* pdest;

        ErrorCode result;
        uint64_t available;
        // Scope the lock output so its lifetime ends before the flush path.
        {
            uint64_t uiavail = 0;
            pdest = 0;
            result = LockAtWrite(pdest, uiavail, auiPosition);
            if (result == EC_NONE)
                available = uiavail;
        }
        if (result == EC_NONE)
        {
            char* destination = static_cast<char*>(pdest);
            do
            {
                if (remaining == 0)
                    break;

                if (available != 0)
                {
                    uiwrite = available < remaining ? available : remaining;
                    memcpy_s(destination, static_cast<unsigned int>(available), source, uiwrite);
                    uiPosInStream += uiwrite;
                    source += uiwrite;
                    uiwritten += uiwrite;
                    remaining -= uiwrite;
                    available -= static_cast<unsigned int>(uiwrite);
                }
                else
                {
                    void* const& buffer = pBuffer;
                    uint64_t flushed = 0;
                    result = Traits::Write(rStream, buffer, uiBufferSize, flushed);
                    uiStartPosInStream = uiPosInStream;
                    available = uiBufferSize;
                    uiEndPosInStream = uiStartPosInStream + available;

                    if (result == EC_NONE && remaining >= available)
                    {
                        uint64_t directBytes = remaining - remaining % available;
                        if (directBytes != 0)
                        {
                            result = Traits::Write(rStream, source, directBytes, uiwrite);
                            if (result == EC_NONE)
                            {
                                uiPosInStream += uiwrite;
                                source += uiwrite;
                                uiwritten += uiwrite;
                                remaining -= uiwrite;
                                if (uiwrite == directBytes)
                                {
                                    uiStartPosInStream = uiPosInStream;
                                    uiEndPosInStream = uiStartPosInStream + uiBufferSize;
                                    available = uiBufferSize;
                                }
                                else
                                {
                                    uiStartPosInStream = uiPosInStream - (uiPosInStream % uiBufferSize);
                                    uiEndPosInStream = uiStartPosInStream + uiBufferSize;
                                    available = static_cast<unsigned int>(uiEndPosInStream - uiPosInStream);
                                }
                            }
                        }
                    }

                    const uint64_t offset = uiPosInStream - uiStartPosInStream;
                    destination = static_cast<char*>(buffer) + offset;
                }
            } while (result == EC_NONE);
        }

        uiFlags &= ~SF_LOCKED;
        auiWrite = uiwritten;
        return result;
    }

    template ErrorCode StreamBuffer<LooseFileSBTraits>::WriteAt(const void*, uint64_t, uint64_t, uint64_t&);
}
