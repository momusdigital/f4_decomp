// Functions of Scaleform/gfx/GFx_Stream in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1422fa590  Scaleform/gfx/GFx_Stream.cpp:192
struct File
{
    virtual int32_t unk00() = 0;
    virtual int32_t GetFilePath() = 0;
    virtual int32_t IsValid() = 0;
    virtual int32_t IsWritable() = 0;
    virtual int32_t Tell() = 0;
    virtual int32_t LTell() = 0;
    virtual int32_t GetLength() = 0;
    virtual int32_t LGetLength() = 0;
    virtual int32_t GetErrorCode() = 0;
    virtual int32_t Write() = 0;
    virtual int32_t read(void* dest, int32_t count) = 0;
};

struct Stream
{
    uint8_t unk00[0x20];
    File* pInput;
    uint8_t LTell[0x24];
    uint32_t Pos;
    uint32_t DataSize;
    uint32_t FilePos;
    bool ResyncFile;
    uint8_t unk59[7];
    uint8_t* pBuffer;
    uint32_t BufferSize;
    uint8_t inlineBuffer[0x200];
    bool PopulateBuffer(int32_t requested);
};

bool Stream::PopulateBuffer(int32_t size)
{
    Stream* stream = this;

    if (DataSize == 0)
    {
        File* initialSource = stream->pInput;
        if (initialSource != nullptr)
        {
            int32_t value = initialSource->Tell();
            stream->ResyncFile = false;
            stream->FilePos = value;
        }
    }

    if (stream->Pos < stream->DataSize)
    {
        memmove(stream->pBuffer, stream->pBuffer + stream->Pos, stream->DataSize - stream->Pos);
        stream->DataSize -= stream->Pos;
        stream->Pos = 0;
    }
    else
    {
        stream->Pos = 0;
        stream->DataSize = 0;
    }

    File* source = stream->pInput;
    if (source != nullptr)
    {
        int32_t space = (int32_t)(stream->BufferSize - stream->DataSize);
        int32_t read = source->read(stream->pBuffer + stream->DataSize, space);
        if (read < space)
        {
            if (read > 0)
            {
                stream->DataSize += read;
                stream->FilePos += read;
            }
            memset(stream->pBuffer + stream->DataSize, 0, stream->BufferSize - stream->DataSize);
            int32_t available = (int32_t)(stream->DataSize - stream->Pos);
            bool enough = size <= available;
            if (available < size)
                stream->DataSize = stream->Pos + size;
            return enough;
        }
        stream->DataSize += read;
        stream->FilePos += read;
        return true;
    }
    else
    {
        stream->pBuffer = stream->inlineBuffer;
        stream->BufferSize = 0x200;
        memset(stream->inlineBuffer, 0, 0x200);
        stream->Pos = 0;
        stream->DataSize = stream->BufferSize;
        stream->FilePos += stream->BufferSize;
        return false;
    }
}
