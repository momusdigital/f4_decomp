// Functions of bspathfinding/MovementDefines in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "types/BSPathingStreamWrite.h"
#include "shared/BSPathingStreamRead.h"

// @f4 0x14255ab20  bspathfinding/MovementDefines.cpp:63
class FloatSink {
public:
    virtual void unk00();
    virtual void unk08(float value);
};

void Movement_MaxSpeeds_Write(const float* values, FloatSink* arStream)
{
    for (uint64_t outer = 7; outer != 0; --outer) {
        for (uint64_t inner = 4; inner != 0; --inner) {
            arStream->unk08(*values);
            values += 1;
        }
    }
}

// @f4 0x14255ab90  bspathfinding/MovementDefines.cpp:77
class Source;

class Source
{
public:
    virtual void unk00();
    virtual void unk08(void* dest);
};

void Movement_MaxSpeeds_Read(void* dest, Source* arStream)
{
    uint32_t* out = (uint32_t*)dest;
    for (int i = 0; i < 7; ++i)
    {
        for (int j = 0; j < 4; ++j)
            arStream->unk08(&out[j]);
        out += 4;
    }
}

// @f4 0x14255ac00  bspathfinding/MovementDefines.cpp:152
struct TypeData {
    uint8_t unk00[8];
    float unk08[28];
    float fFloatHeight;
    float fFlightAngleGain;
};

struct Vtbl {
    void (*unk00)(void* self, void* arg);
    void (*unk08)(void* self, float value);
};

extern "C" void Movement_TypeData_Write(TypeData* self, Vtbl** arStream)
{
    Vtbl* v = *arStream;
    v->unk00(arStream, self);
    float* p = self->unk08;
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            Vtbl* v2 = *arStream;
            v2->unk08(arStream, *p);
            ++p;
        }
    }
    Vtbl* v3 = *arStream;
    v3->unk08(arStream, self->fFloatHeight);
    Vtbl* v4 = *arStream;
    v4->unk08(arStream, self->fFlightAngleGain);
}

// @f4 0x14255acb0  bspathfinding/MovementDefines.cpp:163
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef void (*StoredCallback3)(uint64_t, uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);

void Movement_TypeData_Read(int64_t self,int64_t *arStream)

{

  int64_t value1;

  int64_t value2;

  int64_t value3;

  (*reinterpret_cast<const StoredCallback1*>(*arStream))((uint64_t)(arStream), (uint64_t)(self));

  value1 = self + 8;

  value2 = 7;

  do {

    value3 = 4;

    do {

      (*reinterpret_cast<const StoredCallback2*>((*arStream + 8)))((uint64_t)(arStream), (uint64_t)(value1));

      value1 = value1 + 4;

      value3 = value3 + -1;

    } while (value3 != 0);

    value2 = value2 + -1;

  } while (value2 != 0);

  (*reinterpret_cast<const StoredCallback3*>((*arStream + 8)))((uint64_t)(arStream), (uint64_t)(self + 0x78));

  (*reinterpret_cast<const StoredCallback4*>((*arStream + 8)))((uint64_t)(arStream), (uint64_t)(self + 0x7c));

  return;

}

// @f4 0x14255ad60  bspathfinding/MovementDefines.cpp:131
struct IdleThresholds {
    float fDirectionThreshold;
    float fSpeedThreshold;
    float fRotationSpeedThreshold;
};

struct IdleThresholds_Write_VTable {
    void* unk00;
    void (*unk08)(void* self, float value);
};

struct IdleThresholds_Write_Target {
    IdleThresholds_Write_VTable* vtable;
};

extern "C" void IdleThresholds_Write(IdleThresholds* self, IdleThresholds_Write_Target* arStream)
{
    IdleThresholds_Write_VTable* vtable = arStream->vtable;
    vtable->unk08(arStream, self->fDirectionThreshold);
    vtable = arStream->vtable;
    vtable->unk08(arStream, self->fSpeedThreshold);
    vtable = arStream->vtable;
    vtable->unk08(arStream, self->fRotationSpeedThreshold);
}

// @f4 0x14255adb0  bspathfinding/MovementDefines.cpp:141
struct Stream {
    virtual void Unused0();
    virtual void Transfer(void* value);
};

// Passes the record's three 32-bit values through the stream's second virtual function, one after the other.
void IdleThresholds_Read(uint32_t* values, Stream* arStream)
{
    arStream->Transfer(values);
    arStream->Transfer(values + 1);
    arStream->Transfer(values + 2);
}

// @f4 0x14255ae00  bspathfinding/bspathingstream.h:122
// Virtual-slot interface used by the walk below. The call site reads the
// vfptr at +0 and dispatches through slot 1 (offset +8) with the element
// pointer in the second argument.
class ElementVisitor {
public:
    virtual void v00();
    virtual void v01(int* element);
};

// Walks seven groups of four consecutive 32-bit elements and offers each
// element to the visitor. Always reports success.
bool BSPathingStreamRead_Read_Movement_MaxSpeeds(ElementVisitor* self, int* arRetVal) {
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            self->v01(arRetVal);
            ++arRetVal;
        }
    }
    return true;
}

// @f4 0x14255ae70  bspathfinding/bspathingstream.h:215

extern "C" bool BSPathingStreamWrite_Write_Movement_MaxSpeeds(BSPathingStreamWrite* self, float* arVal)
{
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            float v = *arVal;
            typedef void (*Fn)(BSPathingStreamWrite*, float);
            self->DoWrite(v);
            ++arVal;
        }
    }
    return true;
}

// @f4 0x14255aee0  bspathfinding/bspathingstream.h:69

extern "C" bool BSPathingStream_Trait_Movement_MaxSpeeds_Read(BSPathingStreamRead* arStream, uint32_t* arVal)
{
    uint32_t* rbx = arVal;
    uint64_t ebp = 7;
    do {
        uint64_t edi = 4;
        do {
            void** vtable = *reinterpret_cast<void***>(arStream);
            typedef bool (*Fn)(BSPathingStreamRead*, uint32_t*);
            Fn fn = reinterpret_cast<Fn>(vtable[1]);
            fn(arStream, rbx);
            rbx += 1;
            --edi;
        } while (edi != 0);
        --ebp;
    } while (ebp != 0);
    return true;
}

// @f4 0x14255af50  bspathfinding/bspathingstream.h:64

extern "C" bool BSPathingStream_Trait_Movement_MaxSpeeds_Write(BSPathingStreamWrite* arStream, float* arVal)
{
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j) {
            float v = *arVal;
            typedef void (*Fn)(BSPathingStreamWrite*, float);
            arStream->DoWrite(v);
            ++arVal;
        }
    }
    return true;
}

// @f4 0x142b401d0  bscore/bscoremath.h:47
extern float DEG_1_MovementDefines;
extern float DEG_15_MovementDefines;

// Derives one global setting from another at startup.
void init_DEG_15_MovementDefines()
{
    DEG_15_MovementDefines = DEG_1_MovementDefines * 15.0f;
}

// @f4 0x142b401f0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_MovementDefines;
extern float DEG_1_MovementDefines;

void init_DEG_1_MovementDefines()
{
    DEG_1_MovementDefines = DEG_TO_RAD_MovementDefines;
}

// @f4 0x142b40210  bspathfinding/MovementDefines.h:247
extern float DEG_15_MovementDefines;
extern float fMaxAngleToConsiderForwardC_MovementDefines;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementDefines()
{
    fMaxAngleToConsiderForwardC_MovementDefines = DEG_15_MovementDefines;
}

// @f4 0x142b40230  bspathfinding/MovementDefines.h:205
extern float DEG_1_MovementDefines;
extern float fSmallAngleS_MovementDefines;

void init_Movement_Constants_fSmallAngleS_MovementDefines()
{
    fSmallAngleS_MovementDefines = DEG_1_MovementDefines;
}

// @f4 0x142b40250  bspathfinding/MovementDefines.h:208
extern float DEG_1_MovementDefines;
extern float fSmallAngleSpeedS_MovementDefines;

void init_Movement_Constants_fSmallAngleSpeedS_MovementDefines()
{
    fSmallAngleSpeedS_MovementDefines = DEG_1_MovementDefines;
}
