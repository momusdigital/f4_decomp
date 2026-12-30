// Functions of Umbra/StreamWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x1428f6eb0
class Source {
public:
    virtual void Unk00();
    virtual int State();  // slot 1
};
struct Object {
    Source* source;  // 00
    bool active;               // 08
};

// While active, stays active only when the source's state (slot 1) is value.
void Umbra_StreamWriter_put(Object* object, void* unused, int value)
{
    if (object->active) {
        object->active = object->source->State() == value;
    }
}

// @f4 0x1428f6ef0
class Stream {
public:
    virtual void Unk00();
    virtual int Write(const void* buffer, uint32_t size);  // slot 1
};
struct Writer {
    Stream* stream;  // 00
    bool ok;                   // 08
};

// Writes the text while the writer is ok, staying ok only when all of it was written.
void Umbra_StreamWriter_putStr(Writer* writer, const char* text)
{
    uint32_t length = static_cast<uint32_t>(strlen(text));
    if (writer->ok) {
        writer->ok = writer->stream->Write(text, length) == static_cast<int>(length);
    }
}
