// Functions of game/ai/movement/MovementParametersFixed in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1409c3f60  game/ai/movement/MovementParametersFixed.cpp:127
// Read: reads the fixed movement parameters from a stream: three floats at +0x1c, +0x20 and +0x24, then the
// three floats at +0x10, +0x14 and +0x18, each clamped to 0..1, and last the float at +0x28. Every value comes from the
// stream's float reader (vtable slot 1); its answer is not used. The class name is from RTTI (its vtable holds this
// function in slot 8); its fields and the stream are private stand-ins named by offset.

class BSPathingStreamRead
{
public:
    virtual bool unknown000();
    virtual bool unknown008(float& value);
};

class MovementParametersFixed   // src: RTTI
{
public:
    void Read(BSPathingStreamRead& stream);

    uint8_t unknown000[0x10];
    float MaxRotationSpeedMult_x;
    float MaxRotationSpeedMult_y;
    float MaxRotationSpeedMult_z;
    float fMaxSpeed;
    float fAcceleration;
    float fDeceleration;
    float fAngleAcceleration;
};

void MovementParametersFixed::Read(BSPathingStreamRead& arStream)
{
    arStream.unknown008(fMaxSpeed);
    arStream.unknown008(fAcceleration);
    arStream.unknown008(fDeceleration);
    arStream.unknown008(MaxRotationSpeedMult_x);
    arStream.unknown008(MaxRotationSpeedMult_y);
    arStream.unknown008(MaxRotationSpeedMult_z);
    if (MaxRotationSpeedMult_x > 1.0f)
        MaxRotationSpeedMult_x = 1.0f;
    else if (MaxRotationSpeedMult_x < 0.0f)
        MaxRotationSpeedMult_x = 0.0f;
    if (MaxRotationSpeedMult_y > 1.0f)
        MaxRotationSpeedMult_y = 1.0f;
    else if (MaxRotationSpeedMult_y < 0.0f)
        MaxRotationSpeedMult_y = 0.0f;
    if (MaxRotationSpeedMult_z > 1.0f)
        MaxRotationSpeedMult_z = 1.0f;
    else if (MaxRotationSpeedMult_z < 0.0f)
        MaxRotationSpeedMult_z = 0.0f;
    arStream.unknown008(fAngleAcceleration);
}
