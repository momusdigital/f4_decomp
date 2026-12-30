// Functions of shared/tesforms/character/BGSCharacterMorph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include "enums/BSContainer.h"

// @f4 0x1402a2c70  shared/tesforms/character/BGSCharacterMorph.cpp:41
struct FloatCompareStruct
{
    float field_00;
    float field_04;
    float field_08;
    float field_0c;
    float field_10;
    float field_14;
    float field_18;
    float field_1c;
    float field_20;
};

extern "C" bool BGSCharacterMorph_Transform_operator_eq(const FloatCompareStruct* self, const FloatCompareStruct* arComp)
{
    if (self->field_00 == arComp->field_00 &&
        self->field_04 == arComp->field_04 &&
        self->field_08 == arComp->field_08 &&
        self->field_0c == arComp->field_0c &&
        self->field_10 == arComp->field_10 &&
        self->field_14 == arComp->field_14 &&
        self->field_18 == arComp->field_18 &&
        self->field_1c == arComp->field_1c &&
        self->field_20 == arComp->field_20)
    {
        return true;
    }

    return false;
}

// @f4 0x1402a3060  shared/tesforms/character/BGSCharacterMorph.cpp:87
struct MorphPoint {
  float x, y, z;
};

struct FaceMorphValues {
  MorphPoint position, rotation;
  float scale;
  float extra[2];
};

struct MorphReader {
  const unsigned char *begin;
  unsigned length;
  const unsigned char *cursor;

  void read(float &value) {
    unsigned char *bytes = reinterpret_cast<unsigned char *>(&value);
    for (unsigned i = 0; i < sizeof(value); ++i) {
      bytes[i] = *cursor;
      ++cursor;
    }
  }
};

// src: reasoned from the paired face-morph writer
void ReadFaceMorphValues(FaceMorphValues &morph, MorphReader &arStream) {
  arStream.read(morph.position.x);
  arStream.read(morph.position.y);
  arStream.read(morph.position.z);
  arStream.read(morph.rotation.x);
  arStream.read(morph.rotation.y);
  arStream.read(morph.rotation.z);
  arStream.read(morph.scale);
  arStream.read(morph.extra[0]);
  arStream.read(morph.extra[1]);

  if (morph.position.x == FLT_MAX)
    morph.position.x = 0.0f;
  if (morph.position.y == FLT_MAX)
    morph.position.y = 0.0f;
  if (morph.position.z == FLT_MAX)
    morph.position.z = 0.0f;
  if (morph.rotation.x == FLT_MAX)
    morph.rotation.x = 0.0f;
  if (morph.rotation.y == FLT_MAX)
    morph.rotation.y = 0.0f;
  if (morph.rotation.z == FLT_MAX)
    morph.rotation.z = 0.0f;
  if (morph.scale == FLT_MAX)
    morph.scale = 0.0f;
  if (morph.extra[0] == FLT_MAX)
    morph.extra[0] = 0.0f;
  if (morph.extra[1] == FLT_MAX)
    morph.extra[1] = 0.0f;
}

// @f4 0x1402a3730  shared/tesforms/character/BGSCharacterMorph.cpp:155
struct Arg2;
struct Object;
struct Type2_0;

struct Arg2
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
	float f24;
	float f28;
	float f2c;
	float f30;
	float f34;
	float f38;
	float f3c;
	float f40;
	float f44;
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	unsigned int u0;
};

unsigned int BGSCharacterMorph_lambda_8bf1454f_operator_call(Object* apThis, void*, Arg2* apMinMax)
{
	if (apMinMax)
	{
	if (0.0f != apMinMax->f0)
	{
	apThis->p0->u0 = apThis->p0->u0 | 1;
	}
	if (0.0f != apMinMax->f24)
	{
	apThis->p0->u0 = apThis->p0->u0 | 1;
	}
	if (0.0f != apMinMax->f4)
	{
	apThis->p0->u0 = apThis->p0->u0 | 2;
	}
	if (0.0f != apMinMax->f28)
	{
	apThis->p0->u0 = apThis->p0->u0 | 2;
	}
	if (0.0f != apMinMax->f8)
	{
	apThis->p0->u0 = apThis->p0->u0 | 4;
	}
	if (0.0f != apMinMax->f2c)
	{
	apThis->p0->u0 = apThis->p0->u0 | 4;
	}
	if (0.0f != apMinMax->fc)
	{
	apThis->p0->u0 = apThis->p0->u0 | 8;
	}
	if (0.0f != apMinMax->f30)
	{
	apThis->p0->u0 = apThis->p0->u0 | 8;
	}
	if (0.0f != apMinMax->f10)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x10;
	}
	if (0.0f != apMinMax->f34)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x10;
	}
	if (0.0f != apMinMax->f14)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x20;
	}
	if (0.0f != apMinMax->f38)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x20;
	}
	if (0.0f != apMinMax->f18)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x40;
	}
	if (0.0f != apMinMax->f3c)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x40;
	}
	if (0.0f != apMinMax->f1c)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x80;
	}
	if (0.0f != apMinMax->f40)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x80;
	}
	if (0.0f != apMinMax->f20)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x100;
	}
	if (0.0f != apMinMax->f44)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x100;
	}
	}
	return BSContainer::Continue;
}
