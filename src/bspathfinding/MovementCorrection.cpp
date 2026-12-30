// Functions of bspathfinding/MovementCorrection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "shared/Point3.h"

// @f4 0x142536d20  bspathfinding/MovementCorrection.cpp:45
// Clears the first 32-bit field and the 20 bytes at +0x7C (two 64-bit values and a 32-bit value); returns the object.
char* MovementCorrection_ctor(char* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0;
    *reinterpret_cast<uint64_t*>(object + 0x7C) = 0;
    *reinterpret_cast<uint64_t*>(object + 0x84) = 0;
    *reinterpret_cast<uint32_t*>(object + 0x8C) = 0;
    return object;
}

// @f4 0x142536d40  bspathfinding/MovementCorrection.cpp:51
// Does nothing (an empty override or callback).
void MovementCorrection_dtor()
{
}

// @f4 0x142536d50  bspathfinding/MovementCorrection.cpp:63
namespace ns_MovementCorrection_ctor_2 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct MovementCorrection {
    uint32_t f00;
    uint8_t unk04[0x78];
    uint32_t f7c;
    uint32_t f80;
    uint32_t f84;
    uint32_t f88;
    uint32_t f8c;
};

extern "C" MovementCorrection* MovementCorrection_ctor_2(MovementCorrection* dst, const MovementCorrection& arCorrection)
{
    dst->f00 = arCorrection.f00;
    dst->f7c = arCorrection.f7c;
    dst->f80 = arCorrection.f80;
    dst->f84 = arCorrection.f84;
    dst->f88 = arCorrection.f88;
    dst->f8c = arCorrection.f8c;
    memcpy_s(&dst->f00 + 1, 0x78, &arCorrection.f00 + 1, 0x78);
    return dst;
}
}   // namespace ns_MovementCorrection_ctor_2

// @f4 0x142536dc0  bspathfinding/MovementCorrection.cpp:72
namespace ns_MovementCorrection_operator_assign {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Cls {
    uint32_t f00;
    uint8_t unk04[0x78];
    uint32_t f7c;
    uint32_t f80;
    uint32_t f84;
    uint32_t f88;
    uint32_t f8c;
};

extern "C" Cls* MovementCorrection_operator_assign(Cls* dst, Cls* arCorrection)
{
    dst->f00 = arCorrection->f00;
    dst->f7c = arCorrection->f7c;
    dst->f80 = arCorrection->f80;
    dst->f84 = arCorrection->f84;
    dst->f88 = arCorrection->f88;
    dst->f8c = arCorrection->f8c;
    memcpy_s(&dst->f00 + 1, 0x78, &arCorrection->f00 + 1, 0x78);
    return dst;
}
}   // namespace ns_MovementCorrection_operator_assign

// @f4 0x142536e30  bspathfinding/MovementCorrection.cpp:116
namespace ns_MovementCorrection_SetupCorrectionTargetPosVelAndIdle {
struct IdleResultMovementData {
    NiPoint3 p0; float pad0;
    NiPoint3 p1; float pad1;
    NiPoint3 p2; float pad2;
    NiPoint3 p3; float pad3;
    NiPoint3 p4; float pad4;
    NiPoint3 p5; float pad5;
    char pad6[0xa0 - 0x60];
    uint32_t fTotalTime;
    float fStartTime;
    float fEndTime;
    float fStartRotTime;
    float fEndRotTime;
};
class MovementCorrection {
public:
    void SetupCorrectionTargetPosVelAndIdle(const IdleResultMovementData& arAnimData, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrientation, const NiPoint3& arTargetVelocity, const NiPoint3& arTargetRotSpeed);
    uint32_t eCorrectionType;
    NiPoint3 Parameters[10];
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    uint32_t fTotalTime;
};

void MovementCorrection::SetupCorrectionTargetPosVelAndIdle(const IdleResultMovementData& arAnimData, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrientation, const NiPoint3& arTargetVelocity, const NiPoint3& arTargetRotSpeed) {
    Parameters[0] = arTargetLocation;
    Parameters[1] = arTargetOrientation;
    Parameters[2] = arTargetVelocity;
    Parameters[3] = arAnimData.p0;
    Parameters[4] = arAnimData.p1;
    Parameters[5] = arAnimData.p2;
    Parameters[6] = arAnimData.p3;
    Parameters[7] = arTargetRotSpeed;
    Parameters[8] = arAnimData.p4;
    Parameters[9] = arAnimData.p5;
    fCorrectionStartTime = arAnimData.fStartTime;
    fCorrectionEndTime = arAnimData.fEndTime;
    fCorrectionStartRotateTime = arAnimData.fStartRotTime;
    fCorrectionEndRotateTime = arAnimData.fEndRotTime;
    uint32_t t = arAnimData.fTotalTime;
    eCorrectionType = 1;
    fTotalTime = t;
}
}   // namespace ns_MovementCorrection_SetupCorrectionTargetPosVelAndIdle

// @f4 0x142536f60  bspathfinding/MovementCorrection.cpp:92
// Rotation stored as a quaternion.
struct Quaternion
{
    float w;
    float x;
    float y;
    float z;
};

// Source transform: two points, a scale and a rotation.
struct SourceTransform
{
    Point3 origin;          // 0x00
    float pad0c;
    Point3 direction;       // 0x10
    uint8_t pad1c[0x84];
    float scale;            // 0xa0
    Quaternion rotation;    // 0xa4
};

// A typed shape record built from a source transform and two endpoints.
struct ShapeRecord
{
    uint32_t type;
    Point3 start;           // 0x04
    Point3 end;             // 0x10
    uint8_t pad1c[0xc];
    Point3 origin;          // 0x28
    Point3 direction;       // 0x34
    uint8_t pad40[0x3c];
    Quaternion rotation;    // 0x7c
    float scale;            // 0x8c
};

// Fills the record as a type-2 shape between start and end.
void MovementCorrection_SetupCorrectionFixedDelta(ShapeRecord* record, const SourceTransform* source, const Point3* start, const Point3* end)
{
    record->start = *start;
    record->end = *end;
    record->origin = source->origin;
    record->direction = source->direction;
    record->rotation = source->rotation;
    record->scale = source->scale;
    record->type = 2;
}

// @f4 0x142537000  bspathfinding/MovementCorrection.cpp:146
struct IdleResultMovementData {
    NiPoint3 p0; float pad0;
    NiPoint3 p1; float pad1;
    NiPoint3 p2; float pad2;
    NiPoint3 p3; float pad3;
    NiPoint3 p4; float pad4;
    NiPoint3 p5; float pad5;
    char pad6[0xa0 - 0x60];
    uint32_t fTotalTime;
    float fStartTime;
    float fEndTime;
    float fStartRotTime;
    float fEndRotTime;
};
class MovementCorrection {
public:
    void SetupCorrectionUpdateToFaceTarget(const IdleResultMovementData& arAnimData, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrientation, const NiPoint3& arTargetVelocity, const NiPoint3& arTargetRotSpeed);
    uint32_t eCorrectionType;
    NiPoint3 Parameters[10];
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    uint32_t fTotalTime;
};

void MovementCorrection::SetupCorrectionUpdateToFaceTarget(const IdleResultMovementData& arAnimData, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrientation, const NiPoint3& arTargetVelocity, const NiPoint3& arTargetRotSpeed) {
    Parameters[0] = arTargetLocation;
    Parameters[1] = arTargetOrientation;
    Parameters[2] = arTargetVelocity;
    Parameters[3] = arAnimData.p0;
    Parameters[4] = arAnimData.p1;
    Parameters[5] = arAnimData.p2;
    Parameters[6] = arAnimData.p3;
    Parameters[7] = arTargetRotSpeed;
    Parameters[8] = arAnimData.p4;
    Parameters[9] = arAnimData.p5;
    fCorrectionStartTime = arAnimData.fStartTime;
    fCorrectionEndTime = arAnimData.fEndTime;
    fCorrectionStartRotateTime = arAnimData.fStartRotTime;
    fCorrectionEndRotateTime = arAnimData.fEndRotTime;
    uint32_t t = arAnimData.fTotalTime;
    eCorrectionType = 3;
    fTotalTime = t;
}

// @f4 0x142537130  bspathfinding/MovementCorrection.cpp:168
struct Obj {
    int m_value;
};

void MovementCorrection_ClearCorrection(Obj* self) { self->m_value = 0; }

// @f4 0x142537140  bspathfinding/MovementCorrection.cpp:178
bool MovementCorrection_ComputeCorrectionTargetPosVelAndIdle(void* object, void* first, void* second);
bool MovementCorrection_ComputeCorrectionFixedDelta(void* object, void* first, void* second);

// Dispatches on the kind in the first field: kinds 1 and 3 go to MovementCorrection_ComputeCorrectionTargetPosVelAndIdle, kind 2 to MovementCorrection_ComputeCorrectionFixedDelta; any other
// kind answers false.
bool MovementCorrection_ComputeCorrection(uint32_t* object, void* first, void* second)
{
    switch (*object) {
    case 1:
    case 3:
        return MovementCorrection_ComputeCorrectionTargetPosVelAndIdle(object, first, second);
    case 2:
        return MovementCorrection_ComputeCorrectionFixedDelta(object, first, second);
    }
    return false;
}

// @f4 0x142537170  bspathfinding/MovementCorrection.cpp:382
struct Cls_142537170 {
    uint8_t unk00[0xc];
    float f0c[28];
    float f7c;
    float f80;
    float f84;
    float f88;
    float f8c;
};

struct Vtbl_142537170 {
    uint8_t unk00[8];
    void (*fn08)(void* self, float value);
    uint8_t unk10[0x10];
    void (*fn20)(void* self, uint32_t value);
};

extern "C" void MovementCorrection_Write(Cls_142537170* self, void* writer)
{
    Vtbl_142537170* vtbl = *reinterpret_cast<Vtbl_142537170**>(writer);
    vtbl->fn20(writer, *reinterpret_cast<uint32_t*>(self));
    float* p = self->f0c;
    for (int i = 0; i < 10; ++i) {
        Vtbl_142537170* v = *reinterpret_cast<Vtbl_142537170**>(writer);
        v->fn08(writer, *(p - 2));
        v = *reinterpret_cast<Vtbl_142537170**>(writer);
        v->fn08(writer, *(p - 1));
        v = *reinterpret_cast<Vtbl_142537170**>(writer);
        v->fn08(writer, *p);
        p += 3;
    }
    Vtbl_142537170* v = *reinterpret_cast<Vtbl_142537170**>(writer);
    v->fn08(writer, self->f7c);
    v = *reinterpret_cast<Vtbl_142537170**>(writer);
    v->fn08(writer, self->f80);
    v = *reinterpret_cast<Vtbl_142537170**>(writer);
    v->fn08(writer, self->f8c);
    v = *reinterpret_cast<Vtbl_142537170**>(writer);
    v->fn08(writer, self->f84);
    v = *reinterpret_cast<Vtbl_142537170**>(writer);
    v->fn08(writer, self->f88);
}

// @f4 0x142537250  bspathfinding/MovementCorrection.cpp:399
namespace ns_MovementCorrection_Read {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct BSPathingStreamRead;
struct MovementCorrection;

struct BSPathingStreamRead
{
    virtual void vf0();
    virtual void vf1(void*);
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};

struct MovementCorrection
{
    void Read(BSPathingStreamRead& arStream);
    int eCorrectionType; // +0x0
    uint8_t pad4[0x8];
    unsigned char mc; // +0xc
    uint8_t padd[0x6f];
    unsigned char m7c; // +0x7c
    uint8_t pad7d[0x3];
    unsigned char m80; // +0x80
    uint8_t pad81[0x3];
    unsigned char m84; // +0x84
    uint8_t pad85[0x3];
    unsigned char m88; // +0x88
    uint8_t pad89[0x3];
    unsigned char m8c; // +0x8c
};


// src: PC_PDB_2019 0x142537250
void MovementCorrection::Read(BSPathingStreamRead& arStream)
{
    {
        int tmp;
        arStream.vf4(&tmp);
        this->eCorrectionType = tmp;
    }
    void* cur = &this->mc;
    __int64 cur2 = 0xa;
    do
    {
        arStream.vf1((uint8_t*)cur - 8);
        arStream.vf1((uint8_t*)cur - 4);
        arStream.vf1(cur);
        cur = (uint8_t*)cur + 0xc;
        cur2 = cur2 - 1;
    } while ((cur2) != 0);
    arStream.vf1(&this->m7c);
    arStream.vf1(&this->m80);
    arStream.vf1(&this->m8c);
    arStream.vf1(&this->m84);
    arStream.vf1(&this->m88);
}
}   // namespace ns_MovementCorrection_Read

// @f4 0x142537330  bspathfinding/MovementCorrection.cpp:421
struct Source_142537330 { int value0, value1, value2; };
struct Target_142537330 { int status, value0, value1, value2; };

bool MovementCorrection_SetTargetLocation(Target_142537330* self, const Source_142537330* src)
{
    bool ok = (self->status == 1 || self->status == 3);
    if (ok)
    {
        self->value0 = src->value0;
        self->value1 = src->value1;
        self->value2 = src->value2;
    }
    return ok;
}

// @f4 0x142537e00  bspathfinding/bspathingstream.h:142
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source142537e00 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_MovementCorrection_CORRECTION_TYPE(Source142537e00* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}

// @f4 0x142b3c5a0  bscore/bscoremath.h:47
extern float DEG_1_MovementCorrection;
extern float real_41700000;
extern float DEG_15_MovementCorrection;

void init_DEG_15_MovementCorrection()
{
	DEG_15_MovementCorrection = real_41700000 * DEG_1_MovementCorrection;
}

// @f4 0x142b3c5c0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_MovementCorrection;
extern float DEG_1_MovementCorrection;

void init_DEG_1_MovementCorrection()
{
    DEG_1_MovementCorrection = DEG_TO_RAD_MovementCorrection;
}

// @f4 0x142b3c5e0  bspathfinding/MovementDefines.h:247
extern float DEG_15_MovementCorrection;
extern float fMaxAngleToConsiderForwardC_MovementCorrection;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementCorrection()
{
    fMaxAngleToConsiderForwardC_MovementCorrection = DEG_15_MovementCorrection;
}

// @f4 0x142b3c600  bspathfinding/MovementDefines.h:205
extern float DEG_1_MovementCorrection;
extern float fSmallAngleS_MovementCorrection;

void init_Movement_Constants_fSmallAngleS_MovementCorrection()
{
    fSmallAngleS_MovementCorrection = DEG_1_MovementCorrection;
}

// @f4 0x142b3c620  bspathfinding/MovementDefines.h:208
extern float DEG_1_MovementCorrection;
extern float fSmallAngleSpeedS_MovementCorrection;

void init_Movement_Constants_fSmallAngleSpeedS_MovementCorrection()
{
    fSmallAngleSpeedS_MovementCorrection = DEG_1_MovementCorrection;
}
