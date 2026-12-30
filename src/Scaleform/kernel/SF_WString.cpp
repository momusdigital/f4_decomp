// Functions of Scaleform/kernel/SF_WString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x1422f6960  Scaleform/kernel/SF_WString.cpp:24
extern uint64_t Scaleform_WStringBuffer_Resize(uint64_t, uint64_t);

uint64_t * Scaleform_WStringBuffer_ctor(uint64_t *self,int64_t *other)
{
  char resize;

  *self = 0;
  self[1] = 0;
  self[2] = 0;
  self[3] = 0;
  if (*other != 0) {
    resize = (char)Scaleform_WStringBuffer_Resize((uint64_t)(self), (uint64_t)(other[1] + 1));
    if (resize != '\0') {
      memcpy((void *)(*self), (const void *)(*other), (size_t)(other[1] * 2 + 2));
    }
  }
  return self;
}

// @f4 0x1422f69c0  Scaleform/kernel/SF_WString.cpp:32
namespace ns_Scaleform_WStringBuffer_dtor {
extern void* Scaleform_Memory_pGlobalHeap;

struct Vtable {
    void* pad0[12];
    void (*unk60)(void* self, void* arg);
};

struct WStringBuffer {
    void* field00;
    uint64_t unk08;
    void* field10;
};

void Scaleform_WStringBuffer_dtor(WStringBuffer* self)
{
    void* value = self->field00;
    if (value == self->field10 || value == 0)
        return;

    void* global = Scaleform_Memory_pGlobalHeap;
    Vtable* vtable = *(Vtable**)global;
    vtable->unk60(global, value);
}
}   // namespace ns_Scaleform_WStringBuffer_dtor

// @f4 0x1422f69e0  Scaleform/kernel/SF_WString.cpp:66
extern uint64_t Scaleform_SFwcslen(uint64_t);
extern uint64_t Scaleform_WStringBuffer_Resize(uint64_t, uint64_t);

uint64_t * Scaleform_WStringBuffer_operator_assign_SF_WString(uint64_t *argument1,uint64_t *argument2)
{
  uint64_t value1;
  char resize;
  int64_t value3;

  value3 = argument2[1];
  value1 = *argument2;
  if (value3 == -1) {
    value3 = Scaleform_SFwcslen((uint64_t)(value1));
  }
  resize = (char)Scaleform_WStringBuffer_Resize((uint64_t)(argument1), (uint64_t)(value3));
  if ((resize != '\0') && (value3 != 0)) {
    memcpy((void *)(*argument1), (const void *)(value1), (size_t)(value3 * 2 + 2));
  }
  return argument1;
}

// @f4 0x1422f6a50  Scaleform/kernel/SF_WString.cpp:72
extern void Scaleform_UTF8Util_DecodeString(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_String_GetLength(uint64_t);
extern uint64_t Scaleform_WStringBuffer_Resize(uint64_t, uint64_t);

uint64_t * Scaleform_WStringBuffer_operator_assign_String(uint64_t *argument1,uint64_t *argument2)
{
  char resize;
  int64_t length;

  length = Scaleform_String_GetLength((uint64_t)(argument2));
  resize = (char)Scaleform_WStringBuffer_Resize((uint64_t)(argument1), (uint64_t)(length));
  if ((resize != '\0') && (length != 0)) {
    Scaleform_UTF8Util_DecodeString((uint64_t)(*argument1), (uint64_t)((int64_t)(*argument2 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument2 & 0xfffffffffffffffc) & 0x7fffffffffffffff));
  }
  return argument1;
}

// @f4 0x1422f6ac0  Scaleform/kernel/SF_WString.cpp:80
namespace ns_Scaleform_WStringBuffer_operator_assign_char {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_UTF8Util_DecodeString(void*, void*, __int64);
void* Scaleform_UTF8Util_GetLength(void*, __int64);
unsigned char Scaleform_WStringBuffer_Resize(void*, void*);

void* Scaleform_WStringBuffer_operator_assign_char(Object* apArg1, void* putf8str)
{
    void* result = Scaleform_UTF8Util_GetLength(putf8str, -1);
    unsigned char result2 = Scaleform_WStringBuffer_Resize(apArg1, result);
    if (result2 != 0)
    {
        if (result != 0)
        {
            Scaleform_UTF8Util_DecodeString(apArg1->m0, putf8str, -1);
        }
    }
    return apArg1;
}
}   // namespace ns_Scaleform_WStringBuffer_operator_assign_char

// @f4 0x1422f6b20  Scaleform/kernel/SF_WString.cpp:88
namespace ns_Scaleform_WStringBuffer_operator_assign_wchar_t {
uint64_t Scaleform_SFwcslen(const uint16_t* str);
bool Scaleform_WStringBuffer_Resize(void* string, uint64_t length);

struct String
{
    uint16_t* data;
};

static inline uint64_t CountChars(const uint16_t* str)
{
    uint64_t length = 0;
    while (*str != 0)
    {
        ++str;
        ++length;
    }
    return length;
}

String* Scaleform_WStringBuffer_operator_assign_wchar_t(String* string, const uint16_t* pstr)
{
    uint64_t length = CountChars(pstr);

    if (length == 0xFFFFFFFFFFFFFFFFULL)
        length = Scaleform_SFwcslen(pstr);

    if (Scaleform_WStringBuffer_Resize(string, length) && length != 0)
        memcpy(string->data, pstr, length * 2 + 2);

    return string;
}
}   // namespace ns_Scaleform_WStringBuffer_operator_assign_wchar_t

// @f4 0x1422f6ba0  Scaleform/kernel/SF_WString.cpp:38
namespace ns_Scaleform_WStringBuffer_Resize {
namespace Scaleform {
class WStringBuffer;
}
namespace Scaleform {
class WStringBuffer {
public:
    bool Resize(unsigned __int64 size);
};
}

extern int64_t * Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x1422f6ba0
bool Scaleform::WStringBuffer::Resize(unsigned __int64 size)
{
    uint8_t *self = (uint8_t *)this;
    int64_t v1;
    int64_t v2;

    if ((size > *(uint64_t *)(self + 8)) && (size >= *(uint64_t *)(self + 0x18))) {
        v2 = (*(int64_t (**)(int64_t *, uint64_t, uint64_t))(*Scaleform_Memory_pGlobalHeap + 0x50))(Scaleform_Memory_pGlobalHeap,size * 2 + 2,0);
        if (v2 != 0) {
            if (*(int64_t *)self != 0) {
                memcpy((void *)(v2),(const void *)(*(int64_t *)self),*(int64_t *)(self + 8) * 2 + 2);
            }
            *(uint16_t *)(v2 + size * 2) = 0;
            v1 = *(int64_t *)self;
            if ((v1 != *(int64_t *)(self + 0x10)) && (v1 != 0)) {
                (*(void (**)(int64_t *, int64_t))(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,v1);
            }
            *(int64_t *)self = v2;
            *(uint64_t *)(self + 8) = size;
            return true;
        }
        return false;
    }
    if (*(int64_t *)self != 0) {
        *(uint16_t *)(*(int64_t *)self + size * 2) = 0;
    }
    *(uint64_t *)(self + 8) = size;
    return true;
}
}   // namespace ns_Scaleform_WStringBuffer_Resize

// @f4 0x1422f6c70  Scaleform/kernel/SF_WString.cpp:97
extern void Scaleform_UTF8Util_DecodeString(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_UTF8Util_GetLength(uint64_t, uint64_t);
extern uint64_t Scaleform_WStringBuffer_Resize(uint64_t, uint64_t);

void Scaleform_WStringBuffer_SetString_char(uint64_t *self,int64_t putf8str,int64_t utf8Sz)
{
  uint64_t length;
  char resize;

  if (utf8Sz == -1) {
    utf8Sz = -1;
    do {
      utf8Sz = utf8Sz + 1;
    } while (*(char *)(putf8str + utf8Sz) != '\0');
  }
  length = Scaleform_UTF8Util_GetLength((uint64_t)(putf8str), (uint64_t)(utf8Sz));
  resize = (char)Scaleform_WStringBuffer_Resize((uint64_t)(self), (uint64_t)(length));
  if ((resize != '\0') && (utf8Sz != 0)) {
    Scaleform_UTF8Util_DecodeString((uint64_t)(*self), (uint64_t)(putf8str), (uint64_t)(utf8Sz));
  }
  return;
}

// @f4 0x1422f6ce0  Scaleform/kernel/SF_WString.cpp:106
extern uint64_t Scaleform_SFwcslen(uint64_t);
extern uint64_t Scaleform_WStringBuffer_Resize(uint64_t, uint64_t);

void Scaleform_WStringBuffer_SetString_wchar_t(uint64_t *self,uint64_t pstr,int64_t length)
{
  char resize;

  if (length == -1) {
    length = Scaleform_SFwcslen((uint64_t)(pstr));
  }
  resize = (char)Scaleform_WStringBuffer_Resize((uint64_t)(self), (uint64_t)(length));
  if ((resize != '\0') && (length != 0)) {
    memcpy((void *)(*self), (const void *)(pstr), (size_t)(length * 2 + 2));
  }
  return;
}

// @f4 0x1422f6d40  Scaleform/kernel/SF_WString.cpp:114
namespace ns_Scaleform_WStringBuffer_StripTrailingNewLines {
// void Scaleform::WStringBuffer::StripTrailingNewLines()
// src: PC_PDB_2019 0x1422f6d40
namespace Scaleform {

class WStringBuffer
{
public:
    wchar_t* pText;
    __int64 Length;
    void StripTrailingNewLines();
};

// src: PC_PDB_2019 0x1422f6d40
void WStringBuffer::StripTrailingNewLines()
{
    __int64 len = Length;
    if (len > 0 && pText[len - 1] == 0)
        --len;
    for (__int64 i = len - 1; i >= 0; --i)
    {
        if (pText[i] != '\n' && pText[i] != '\r')
            break;
        --Length;
        pText[i] = 0;
    }
}

}
}   // namespace ns_Scaleform_WStringBuffer_StripTrailingNewLines
