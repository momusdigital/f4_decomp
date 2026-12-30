// Functions of Umbra/PatchWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <intrin.h>
#include <math.h>

// @f4 0x14291d430
namespace ns_Umbra_PatchWriter_ctor {
namespace Umbra {

class OutputStream;

// PatchWriter: writes a list of patch entries.
class PatchWriter {
public:
    PatchWriter();  // src: modding community (Buffout 4 PDB)

private:
    OutputStream* stream;
    uint8_t* base;
    bool started;
};

// Constructs a writer with no stream yet.
PatchWriter::PatchWriter() : stream(nullptr), base(nullptr), started(false)
{
}

}  // namespace Umbra
}   // namespace ns_Umbra_PatchWriter_ctor

// @f4 0x14291d490
namespace ns_Umbra_PatchWriter_computeSize {
namespace Umbra {

// PatchWriter: writes a list of patch entries.
class PatchWriter {
public:
    static size_t computeSize(int count);  // src: modding community (Buffout 4 PDB)

private:
    // One patch entry.
    struct Entry {
        uint32_t offset;
        uint32_t size;
        uint32_t value;
    };
};

// The bytes needed for count entries plus the terminating one.
size_t PatchWriter::computeSize(int count)
{
    return (count + 1) * sizeof(Entry);
}

}  // namespace Umbra
}   // namespace ns_Umbra_PatchWriter_computeSize

// @f4 0x14291d4f0
struct Object
{
    void Umbra_PatchWriter_init(void* first, void* second);

    void* first; // 0x00
    void* second; // 0x08
};

// Sets both values.
void Object::Umbra_PatchWriter_init(void* first, void* second)
{
    this->first = first;
    this->second = second;
}
