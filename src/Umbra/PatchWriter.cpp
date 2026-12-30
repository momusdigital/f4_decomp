// Functions of Umbra/PatchWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x14291d440
namespace ns_Umbra_PatchWriter_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint64_t security_cookie;

void Umbra_PatchWriter_dtor(uint64_t *argument1)
{
  uint8_t buffer48 [32];
  uint32_t buffer28 [4];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer48;
  if (*(char *)(argument1 + 2) == '\0') {
    *(uint8_t *)(argument1 + 2) = 1;
    buffer28[0] = 0xfffffffe;
    ((Callback3V)(*(uint64_t *)(*(int64_t *)*argument1 + 8)))((uint64_t)((int64_t *)*argument1), (uint64_t)(buffer28), (uint64_t)(0xc));
  }
  return;
}
}   // namespace ns_Umbra_PatchWriter_dtor

// @f4 0x14291d4a0
namespace ns_Umbra_PatchWriter_finish {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern uint64_t security_cookie;

bool Umbra_PatchWriter_finish(uint64_t *argument1)
{
  int value1;
  uint8_t buffer48 [32];
  uint32_t buffer28 [4];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer48;
  *(uint8_t *)(argument1 + 2) = 1;
  buffer28[0] = 0xfffffffe;
  value1 = (int32_t)(((Callback3R)(*(uint64_t *)(*(int64_t *)*argument1 + 8)))((uint64_t)((int64_t *)*argument1), (uint64_t)(buffer28), (uint64_t)(0xc)));
  return value1 == 0xc;
}
}   // namespace ns_Umbra_PatchWriter_finish

// @f4 0x14291d500
namespace Umbra
{
class OutputStream
{
 public:
    virtual ~OutputStream();
    virtual unsigned int write(const void* data, unsigned int numBytes);
};

class PatchWriter
{
 public:
    bool patch(const void* location, const void* target);

 private:
    OutputStream* m_stream;
    uintptr_t m_base;
};

// src: PDB 1.10.155 0x14291d500 (Umbra::PatchWriter::patch(const void*, const void*))
bool PatchWriter::patch(const void* location, const void* target)
{
    int record[3];
    record[1] = (int)((uintptr_t)location - m_base);
    record[2] = (int)((uintptr_t)target - m_base);
    record[0] = -1;
    return m_stream->write(record, sizeof(record)) == sizeof(record);
}
}

// @f4 0x14291d560
struct Params {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct Inner { void** vtable; };
struct Obj { Inner* inner; uint32_t field8; };

bool Umbra_PatchWriter_patch(Obj* self, uint32_t edx, uint32_t r8, uint32_t r9, void* arg5) {
    Params p;
    p.a = r8;
    p.b = r9 - edx;
    p.c = (uint32_t)((uintptr_t)arg5 - (uintptr_t)self->field8);
    Inner* inner = self->inner;
    return ((uint32_t (*)(Inner*, Params*, uint32_t))inner->vtable[1])(inner, &p, 12) == 12;
}
