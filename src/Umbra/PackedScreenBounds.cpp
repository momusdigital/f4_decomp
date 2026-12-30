// Functions of Umbra/PackedScreenBounds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <string.h>

// @f4 0x142924d80
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
	char pad01[0x3];
	unsigned char u4;
	char pad05[0x3];
	unsigned char u8;
	char pad09[0x3];
	unsigned char uc;
};

struct Object
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	unsigned char u3;
};

void Umbra_PackedScreenBounds_set(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned char)apArg1->u0;
	apThis->u1 = (unsigned char)apArg1->u4;
	apThis->u2 = (unsigned char)apArg1->u8;
	unsigned char v0 = apArg1->uc;
	apThis->u3 = (unsigned char)v0;
}
