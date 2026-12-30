// Functions of Umbra/StreamReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x1428f6b20
class Stream {
public:
    virtual void Unk00();
    virtual int Read(void* buffer, uint32_t size);  // slot 1
};
struct Reader {
    Stream* stream;  // 00
    bool ok;                   // 08
};

// Reads one byte while the reader is ok, staying ok only when it was read.
void Umbra_StreamReader_get_char(Reader* reader, uint8_t* out)
{
    if (reader->ok) {
        uint8_t value;
        reader->ok = reader->stream->Read(&value, 1) == 1;
        *out = value;
    }
}

// @f4 0x1428f6f90
namespace Umbra {
// Growable array (reasoned name; size field at +0x14).
template <class T>
struct Array {
	T* data;
	int capacity;
	int pad0;
	int pad1;
	int size;
	bool pushBack(const T& value);
};
}

// Byte source with a virtual read (reasoned name).
struct UmbraInput {
	virtual void vfunc0();
	virtual int read(void* buffer, int count);
};

struct UmbraLineReader {
	UmbraInput* input;
	bool good;
};

// Reads one line (including the newline) into the array and terminates it
// with a zero byte; returns the number of bytes read, or -1 when none.
int ReadLine(UmbraLineReader* reader, Umbra::Array<char>* out)  // src: reasoned name
{
	int start = out->size;
	char item;
	char c;
	do {
		if (!reader->good)
			break;
		unsigned long long raw;
		bool got = reader->input->read(&raw, 1) == 1;
		c = (char)raw;
		item = c;
		reader->good = got;
		if (!got)
			break;
		out->pushBack(item);
	} while (c != '\n');
	int count = out->size - start;
	if (count == 0)
		return -1;
	item = 0;
	out->pushBack(item);
	return count;
}
