// Functions of lib/libpng-1.5.13/pngget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1424656c0
namespace ns_png_get_valid {
struct Object
{
    uint8_t unknown000[8];
    uint32_t value;
};

uint32_t png_get_valid(Object* object, const Object* other, uint32_t mask)
{
    if (object == nullptr || other == nullptr)
        return 0;
    return other->value & mask;
}
}   // namespace ns_png_get_valid

// @f4 0x1424656e0
namespace ns_png_get_rowbytes {
struct Object
{
    uint8_t unknown000[0x10];
    void* result;
};

void* png_get_rowbytes(Object* object, Object* source)
{
    if (object != nullptr)
    {
        if (source != nullptr)
        {
            return source->result;
        }
    }
    return nullptr;
}
}   // namespace ns_png_get_rowbytes

// @f4 0x142465700
struct Source
{
    uint8_t unknown000[0x130];
    void* unknown130;
};

void* png_get_rows(void* object, Source* source)
{
    if (object != nullptr && source != nullptr)
        return source->unknown130;
    return nullptr;
}

// @f4 0x142465720
namespace ns_png_get_image_width {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};

unsigned int png_get_image_width(unsigned __int64 auiArg0, Arg1* apArg1)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	return apArg1->u0;
	}
	}
	return 0;
}
}   // namespace ns_png_get_image_width

// @f4 0x142465730
struct Owner;
struct Record {
    uint32_t unk00;
    uint32_t value;
};

// Returns record's value when both owner and record are present, else 0.
uint32_t png_get_image_height(const Owner* owner, const Record* record) {
    if (owner && record) {
        return record->value;
    }
    return 0;
}

// @f4 0x142465750
namespace ns_png_get_bit_depth {
struct Object
{
    uint8_t unknown000[0x24];
    bool unknown024;
};

bool png_get_bit_depth(Object* object, Object* source)
{
    if (object != nullptr && source != nullptr)
        return source->unknown024;
    return false;
}
}   // namespace ns_png_get_bit_depth

// @f4 0x142465770
namespace ns_png_get_color_type {
struct Object
{
    uint8_t unknown000[0x25];
    uint8_t unknown025;
};

uint8_t png_get_color_type(void* object, Object* source)
{
    if (object != nullptr && source != nullptr)
        return source->unknown025;
    return 0;
}
}   // namespace ns_png_get_color_type

// @f4 0x142465790
struct Data
{
    uint8_t unknown000[0x27];
    uint8_t unknown027;
};

uint8_t png_get_filter_type(void* object, Data* data)
{
    if (object != nullptr && data != nullptr)
        return data->unknown027;
    return 0;
}

// @f4 0x1424657b0
namespace ns_png_get_interlace_type {
struct Object
{
    uint8_t unknown000[0x28];
    uint8_t unknown028;
};

uint8_t png_get_interlace_type(Object* object, Object* source)
{
    if (object != nullptr && source != nullptr)
        return source->unknown028;
    return 0;
}
}   // namespace ns_png_get_interlace_type

// @f4 0x1424657d0
namespace ns_png_get_compression_type {
struct Arg1;

struct Arg1
{
	char pad00[0x26];
	unsigned char u26;
};

unsigned char png_get_compression_type(unsigned __int64 auiArg0, Arg1* apArg1)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	return (unsigned char)apArg1->u26;
	}
	}
	return 0;
}
}   // namespace ns_png_get_compression_type

// @f4 0x1424657f0
uint32_t png_get_x_pixels_per_meter(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
            if (!((value1 & 0x80) == 0)) {
                const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2 + 0x90);
                if (!(value2 != 1)) {
                    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x88);
                    return value3;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// @f4 0x142465820
uint32_t png_get_y_pixels_per_meter(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
            if (!((value1 & 0x80) == 0)) {
                const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2 + 0x90);
                if (!(value2 != 1)) {
                    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8c);
                    return value3;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// @f4 0x142465850
int png_get_pixels_per_meter(int64_t argument1,int64_t argument2)

{

  int value1;

  if ((((argument1 == 0) || (argument2 == 0)) || ((*(uint8_t *)(argument2 + 8) & 0x80) == 0)) ||

     ((*(char *)(argument2 + 0x90) != '\x01' ||

      (value1 = *(int *)(argument2 + 0x88), value1 != *(int *)(argument2 + 0x8c))))) {

    value1 = 0;

  }

  return value1;

}

// @f4 0x1424658c0
namespace ns_png_get_pixel_aspect_ratio_fixed {
struct Arg1;
struct Local8;

struct Arg1
{
	char pad00[0x8];
	unsigned char u8;
	char pad09[0x7f];
	unsigned int u88;
	unsigned int u8c;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

unsigned int png_muldiv(void*, unsigned int, unsigned int, unsigned int);

unsigned int png_get_pixel_aspect_ratio_fixed(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Local8 kLocal8;
	if (auiArg0)
	{
	if (apArg1)
	{
	if ((apArg1->u8 & 0x80))
	{
	unsigned int u882 = apArg1->u88;
	if (u882)
	{
	unsigned int u8c2 = apArg1->u8c;
	if (u8c2)
	{
	if (u882 <= 0x7fffffff)
	{
	if (u8c2 <= 0x7fffffff)
	{
	unsigned int muldiv = png_muldiv(&kLocal8, u8c2, 0x186a0, u882);
	if ((unsigned int)muldiv)
	{
	return kLocal8.u0;
	}
	}
	}
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_png_get_pixel_aspect_ratio_fixed

// @f4 0x1424659e0
extern "C" int png_muldiv(uint32_t* out, uint32_t value, int a3, int a4);

uint32_t ppi_from_ppm(uint32_t arg) {
    uint32_t out;
    if (arg > 0x7fffffffu || !png_muldiv(&out, arg, 0x7f, 0x1388))
        return 0;
    return out;
}

// @f4 0x142465a20
int png_muldiv(__int64, int, int, int);

int png_get_pixels_per_inch(__int64 value, __int64 obj)
{
    unsigned int value2;
    __int64 value3;
    if (value == 0) goto done;
    if (obj == 0) goto done;
    if ((*(unsigned char*)(obj + 8) & 128) == 0) goto done;
    if (*(unsigned char*)(obj + 0x90) != 1) goto done;
    value2 = *(int*)(obj + 0x88);
    if (value2 != *(int*)(obj + 0x8c)) goto done;
    if (value2 <= 2147483647) goto done2;
    again:
    return 0;
    done:
    value2 = 0;
    done2:
    if ((unsigned int)png_muldiv((__int64)&value3, value2, 127, 5000) == 0) goto again;
    return (unsigned int)(int)value3;
}

// @f4 0x142465a80
namespace ns_png_get_x_pixels_per_inch {
// src: reasoned name (resolves a form value from its runtime state).

extern "C" int32_t png_muldiv(int32_t* result, uint32_t valueId, int32_t minValue,
                                 int32_t maxValue);

struct FormState
{
    uint8_t m_auPad00[0x08];
    uint8_t m_uFlags08;                    // 0x08
    uint8_t m_auPad09[0x88 - 0x09];
    uint32_t m_uValueId88;                 // 0x88
    uint8_t m_auPad8c[0x90 - 0x8c];
    uint8_t m_uMode90;                     // 0x90
};

int32_t png_get_x_pixels_per_inch(void* owner, FormState* state)
{
    int32_t value;
    if (owner != 0 && state != 0 && (state->m_uFlags08 & 0x80) != 0 &&
        state->m_uMode90 == 1)
    {
        uint32_t valueId = state->m_uValueId88;
        if (valueId > 0x7fffffff)
            return 0;
        if (!png_muldiv(&value, valueId, 0x7f, 0x1388))
            goto fail;
    }
    else
    {
        if (!png_muldiv(&value, 0, 0x7f, 0x1388))
            goto fail;
    }
    return value;

fail:
    return 0;
}
}   // namespace ns_png_get_x_pixels_per_inch

// @f4 0x142465ae0
int png_muldiv(__int64, int, int, int);

int png_get_y_pixels_per_inch(__int64 value, __int64 obj)
{
    unsigned int value2;
    __int64 value3;
    if (value == 0) goto done;
    if (obj == 0) goto done;
    if ((*(unsigned char*)(obj + 8) & 128) == 0) goto done;
    if (*(unsigned char*)(obj + 0x90) != 1) goto done;
    value2 = *(int*)(obj + 0x8c);
    if (value2 <= 2147483647) goto done2;
    again:
    return 0;
    done:
    value2 = 0;
    done2:
    if ((unsigned int)png_muldiv((__int64)&value3, value2, 127, 5000) == 0) goto again;
    return (unsigned int)(int)value3;
}

// @f4 0x142466360
extern double real_3ee4f8b588e368f1;

uint64_t png_get_gAMA(int64_t argument1,int64_t argument2,double *argument3)
{
  if (((argument1 == 0) || (argument2 == 0)) || ((*(uint8_t *)(argument2 + 8) & 1) == 0)) {
    return 0;
  }
  *argument3 = (double)*(int *)(argument2 + 0x34) * real_3ee4f8b588e368f1;
  return 1;
}

// @f4 0x142466390
// Second param: flag dword at +0x08, byte field at +0x38.
struct P2_152 {
    char pad1[8];           // Q4 debt (0x00-0x07)
    uint32_t f08;           // +0x08 flags
    char pad2[0x2C];        // Q4 debt (0x0c-0x37)
    uint8_t f38;            // +0x38 byte field
};

int png_get_sRGB(void* p1, P2_152* p2, uint32_t* p3)
{
    if (p1 && p2 && (p2->f08 & 0x800) && p3) {
        *p3 = p2->f38;
        return 0x800;
    }
    return 0;
}

// @f4 0x1424663c0
struct ObservedLayout2 {
    uint8_t unknown0[8];
    uint32_t field8;
    uint8_t unknownc[236];
    uint64_t fieldf8;
    uint64_t field100;
    uint32_t field108;
    uint8_t field10c;
};

uint32_t png_get_iCCP(uint64_t arg1, const ObservedLayout2* typed2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    if (!(arg1 == 0)) {
        if (!(reinterpret_cast<uintptr_t>(typed2) == 0)) {
            const uint32_t value161 = typed2->field8;
            if (!((value161 & 0x1000) == 0)) {
                if (!(arg3 == 0)) {
                    if (!(arg4 == 0)) {
                        if (!(arg5 == 0)) {
                            if (!(arg6 == 0)) {
                                const uint64_t value551 = typed2->fieldf8;
                                *reinterpret_cast<uint64_t*>(arg3) = value551;
                                const uint64_t value701 = typed2->field100;
                                *reinterpret_cast<uint64_t*>(arg5) = value701;
                                const uint32_t value801 = typed2->field108;
                                *reinterpret_cast<uint32_t*>(arg6) = value801;
                                const uint8_t value891 = typed2->field10c;
                                *reinterpret_cast<uint32_t*>(arg4) = static_cast<uint32_t>(value891);
                                return 0x1000;
                            } else {
                                return 0;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 0;
                    }
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

// @f4 0x142466430
// Stand-in for the large record read by the accessors in this block; fields sit at the
// offsets the machine code uses. // src: reasoned name
struct UnkRecord {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t handle;   // 0x110
    uint32_t formId;   // 0x118
};

// png_get_sPLT: copies the handle out and returns the record's id, or 0 when any argument is null.
uint32_t png_get_sPLT(void* owner, UnkRecord* record, uint64_t* out)
{
    if (!owner || !record || !out)
        return 0;
    *out = record->handle;
    return record->formId;
}

// @f4 0x142466460
uint32_t png_get_hIST(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
            if (!((value1 & 0x40) == 0)) {
                if (!(arg3 == 0)) {
                    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x98);
                    *reinterpret_cast<uint64_t*>(arg3) = value2;
                    return 0x40;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// @f4 0x142466490
namespace ns_png_get_IHDR {
struct Arg1;
struct Arg2;
struct Arg3;
struct Arg4;
struct Arg5;
struct Arg7;
struct Arg8;
struct Arg6;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	char pad08[0x1c];
	unsigned char u24;
	unsigned char u25;
	unsigned char u26;
	unsigned char u27;
	unsigned char u28;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg3
{
	unsigned int u0;
};

struct Arg4
{
	unsigned int u0;
};

struct Arg5
{
	unsigned int u0;
};

struct Arg7
{
	unsigned int u0;
};

struct Arg8
{
	unsigned int u0;
};

struct Arg6
{
	unsigned int u0;
};

void png_check_IHDR(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);

unsigned int png_get_IHDR(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3, Arg4* apArg4, Arg5* apArg5, Arg6* apArg6, Arg7* apArg7, Arg8* apArg8)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	if (apArg2)
	{
	if (apArg3)
	{
	if (apArg4)
	{
	if (apArg5)
	{
	apArg2->u0 = apArg1->u0;
	apArg3->u0 = apArg1->u4;
	apArg4->u0 = apArg1->u24;
	apArg5->u0 = apArg1->u25;
	if (apArg7)
	{
	apArg7->u0 = apArg1->u26;
	}
	if (apArg8)
	{
	apArg8->u0 = apArg1->u27;
	}
	if (apArg6)
	{
	apArg6->u0 = apArg1->u28;
	}
	png_check_IHDR(auiArg0, apArg1->u0, apArg1->u4, apArg1->u24, apArg1->u25, apArg1->u28, apArg1->u26, apArg1->u27);
	return 1;
	}
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_png_get_IHDR

// @f4 0x142466760
extern "C" double __cdecl atof(const char* text);

struct NumericRangeInfo {
    char pad0[8];
    uint32_t flags;
    char pad0c[0x110];
    uint8_t rangeType;
    char pad11d[3];
    const char* minText;
    const char* maxText;
};

// Reads the range type and bounds when the info carries a numeric range
// src: reasoned name
uint32_t png_get_sCAL(void* context, NumericRangeInfo* info, uint32_t* rangeType, double* minValue, double* maxValue)
{
    if (!context || !info || !(info->flags & 0x4000)) {
        return 0;
    }
    *rangeType = info->rangeType;
    *minValue = atof(info->minText);
    *maxValue = atof(info->maxText);
    return 0x4000;
}

// @f4 0x1424668a0
uint32_t png_get_sBIT(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x8);
            if (!((value1 & 2) == 0)) {
                if (!(arg3 == 0)) {
                    *reinterpret_cast<uint64_t*>(arg3) = arg2 + 0x58;
                    return 2;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// @f4 0x1424668d0
namespace ns_png_get_text {
struct Arg1;
struct Arg2;
struct Arg3;

struct Arg1
{
	char pad00[0x3c];
	unsigned int u3c;
	char pad40[0x8];
	unsigned __int64 u48;
};

struct Arg2
{
	unsigned __int64 u0;
};

struct Arg3
{
	unsigned int u0;
};

unsigned int png_get_text(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3)
{
	if (auiArg0)
	{
	if (apArg1)
	{
	if ((int)apArg1->u3c > 0)
	{
	if (apArg2)
	{
	apArg2->u0 = apArg1->u48;
	}
	if (apArg3)
	{
	apArg3->u0 = apArg1->u3c;
	}
	return apArg1->u3c;
	}
	}
	}
	if (apArg3)
	{
	apArg3->u0 = 0;
	}
	return 0;
}
}   // namespace ns_png_get_text

// @f4 0x142466910
uint32_t png_get_tIME(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
            if (!((value1 & 0x200) == 0)) {
                if (!(arg3 == 0)) {
                    *reinterpret_cast<uint64_t*>(arg3) = arg2 + 0x50;
                    return 0x200;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// @f4 0x142466940
namespace ns_png_get_tRNS {
struct Obj {
    char pad00[8];
    uint32_t flags;         // 0x08
    char pad0c[0x22 - 0xC];
    uint16_t word;          // 0x22
    char pad24;
    uint8_t type;           // 0x25
    char pad26[0x60 - 0x26];
    void* first;            // 0x60
    char second[8];         // 0x68
};

uint32_t png_get_tRNS(void* context, Obj* obj, void** outFirst, uint32_t* outWord, void** outSecond)
{
    uint32_t result = 0;
    if (context && obj && (obj->flags & 0x10)) {
        if (obj->type == 3) {
            if (outFirst) {
                *outFirst = obj->first;
                result = 0x10;
            }
            if (outSecond)
                *outSecond = obj->second;
        } else {
            if (outSecond) {
                *outSecond = obj->second;
                result = 0x10;
            }
            if (outFirst)
                *outFirst = 0;
        }
        if (outWord) {
            *outWord = obj->word;
            result |= 0x10;
        }
    }
    return result;
}
}   // namespace ns_png_get_tRNS

// @f4 0x1424669c0
uint32_t png_get_unknown_chunks(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg1 == 0)) {
        if (!(arg2 == 0)) {
            if (!(arg3 == 0)) {
                const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0xe8);
                *reinterpret_cast<uint64_t*>(arg3) = value1;
                const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0xf0);
                return value3;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

// @f4 0x1424669f0
namespace ns_png_get_rgb_to_gray_status {
struct Object;

struct Object
{
	char pad00[0x421];
	unsigned char u421;
};

unsigned char png_get_rgb_to_gray_status(Object* apThis)
{
	if (apThis)
	{
	return (unsigned char)apThis->u421;
	}
	return 0;
}
}   // namespace ns_png_get_rgb_to_gray_status

// @f4 0x142466a00
uint64_t png_get_user_chunk_ptr(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x400);
        return value1;
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x142466a10
// src: REASONED reads the selected field, or returns zero for a null pointer.
uint32_t ReadDwordAt1C0OrZero(const uint32_t* fields) {
    if (fields) {
        return fields[112];
    }
    return 0;
}

// @f4 0x142466a20
// src: REASONED reads the selected field, or returns zero for a null pointer.
uint32_t ReadDwordAt46COrZero(const uint32_t* fields) {
    if (fields) {
        return fields[283];
    }
    return 0;
}

// @f4 0x142466a30
// src: REASONED reads the selected field, or returns zero for a null pointer.
uint32_t ReadDwordAt470OrZero(const uint32_t* fields) {
    if (fields) {
        return fields[284];
    }
    return 0;
}

// @f4 0x142466a40
// src: REASONED reads the selected field, or returns zero for a null pointer.
uint32_t ReadDwordAt474OrZero(const uint32_t* fields) {
    if (fields) {
        return fields[285];
    }
    return 0;
}

// @f4 0x142466a50
// png_get_chunk_malloc_max: returns a stored pointer from the object, or null when the
// object pointer itself is null. The field lives at byte offset 0x478.
struct UnknownObject {
    char pad[0x478];
    void* storedPointer;
};

void* png_get_chunk_malloc_max(UnknownObject* object) {
    return object ? object->storedPointer : nullptr;
}

// @f4 0x142466a60
namespace ns_png_get_io_state {
struct Obj {
    char m_pad_0x0[0x4b0];
    int m_value;
};

int png_get_io_state(Obj* self) { return self->m_value; }
}   // namespace ns_png_get_io_state

// @f4 0x142466a70
namespace ns_png_get_io_chunk_type {
struct Obj {
    char m_pad_0x0[0x210];
    int m_value;
};

int png_get_io_chunk_type(Obj* self) { return self->m_value; }
}   // namespace ns_png_get_io_chunk_type

// @f4 0x142466a80
namespace ns_png_get_io_chunk_name {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x210];
    int m210; // +0x210
    uint8_t pad214[0x64];
    unsigned char m278; // +0x278
    unsigned char m279; // +0x279
    unsigned char m27a; // +0x27a
    uint8_t m27b; // +0x27b
    unsigned char m27c; // +0x27c
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* png_get_io_chunk_name(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m278;
    int32_t value = apArg1->m210;
    apArg1->m27c = 0;
    sub->m0 = (unsigned int)value >> 0x18;
    apArg1->m279 = (unsigned int)value >> 0x10;
    apArg1->m27b = (*(unsigned char*)&apArg1->m210);
    apArg1->m27a = (unsigned int)value >> 8;
    return sub;
}
}   // namespace ns_png_get_io_chunk_name
