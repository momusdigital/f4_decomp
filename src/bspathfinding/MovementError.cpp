// Functions of bspathfinding/MovementError in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <float.h>
#include <stdint.h>
#include "fields/MovementErrorTracker.h"
#include "shared/BSPathingStreamRead.h"

// @f4 0x14256a6c0  bspathfinding/MovementError.cpp:37
namespace ns_MovementErrorTracker_ctor {
struct Member10
{
	char data[0x8];
};

#pragma pack(push, 1)
struct MovementErrorTracker
{
	char pad00[0x10];
	Member10 k10;
	unsigned int fTimeWindow;
	unsigned int fTotalTime;
	unsigned int fTotalError;
	unsigned int fTotalErrorXY;
	unsigned int fTotalPredictedDisplacement;
	unsigned __int64 u2c;
	unsigned char Buffering;
};
#pragma pack(pop)
void BSTArrayHeapAllocator_ctor(MovementErrorTracker* apThis);
void BSTArrayBase_ctor(void* apThis);

MovementErrorTracker* MovementErrorTracker_ctor(MovementErrorTracker* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->fTimeWindow = 0x40000000;
	apThis->fTotalTime = 0x7f7fffff;
	apThis->fTotalError = 0x7f7fffff;
	apThis->fTotalErrorXY = 0x7f7fffff;
	apThis->fTotalPredictedDisplacement = 0x7f7fffff;
	apThis->u2c = 0x7f7fffff;
	apThis->Buffering = 0;
	return apThis;
}
}   // namespace ns_MovementErrorTracker_ctor

// @f4 0x14256a720  bspathfinding/MovementError.cpp:43
namespace ns_MovementErrorTracker_dtor {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct MovementErrorTracker : BSTArrayHeapAllocator, BSTArrayBase {
    void MovementErrorTracker_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void MovementErrorTracker::MovementErrorTracker_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_MovementErrorTracker_dtor

// @f4 0x14256a760  bspathfinding/MovementError.cpp:51
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MovementErrorTracker_Reset {
#define NIPOINT3_SPECIAL_MEMBERS

struct MovementErrorFrame {
    // Q14: Construct both positions from their components rather than copying the point.
    explicit MovementErrorFrame(const NiPoint3& location)
        : PredictedLocation(location.x, location.y, location.z),
          ActualLocation(location.x, location.y, location.z),
          PredictedDisplacement(0.0f, 0.0f, 0.0f),
          ActualDisplacement(0.0f, 0.0f, 0.0f), fFrameDelta(0.0f) {}

    NiPoint3 PredictedLocation;
    NiPoint3 ActualLocation;
    NiPoint3 PredictedDisplacement;
    NiPoint3 ActualDisplacement;
    float fFrameDelta;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(T&& item);
    void Reserve(uint32_t count) {
        SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, count, sizeof(T));
    }
};

class MovementErrorTracker {
public:
    void Reset(const NiPoint3& arCurrentLocation, float afTimeWindow);

    BSTArray<MovementErrorFrame, BSTArrayHeapAllocator> Frames;
    float fTimeWindow, fTotalTime, fTotalError, fTotalErrorXY;
    float fTotalPredictedDisplacement, fTotalActualDisplacement;
    uint16_t ErrorBufferSize, ErrorFrameCurrentIndex;
    bool Buffering;
};

// src: PC_PDB_2019 0x14256a760
void MovementErrorTracker::Reset(const NiPoint3& arCurrentLocation, float afTimeWindow)
{
    if (Frames.data)
        Frames.size = 0;
    fTimeWindow = afTimeWindow > 2.0f ? afTimeWindow : 2.0f;
    const uint16_t frameCount = static_cast<uint16_t>(fTimeWindow * 30.0f);
    Frames.Reserve(frameCount);
    ErrorBufferSize = frameCount;
    Buffering = false;
    ErrorFrameCurrentIndex = 0;

    Frames.Add(MovementErrorFrame(arCurrentLocation));
    fTotalTime = 0.0f;
    fTotalError = 0.0f;
    fTotalErrorXY = 0.0f;
    fTotalPredictedDisplacement = 0.0f;
    fTotalActualDisplacement = 0.0f;
}
}   // namespace ns_MovementErrorTracker_Reset
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14256aa60  bspathfinding/MovementError.cpp:104
namespace ns_MovementErrorTracker_IsActorStuck {
// src: PC_PDB_2019 0x14256aa60


__declspec(align(16)) struct NiPoint3A
{
	float x, y, z, w;
};

struct MovementFrame
{
	uint8_t pad0[0x0c];
	float locX;	// 0x0c
	float locY;	// 0x10
	float locZ;	// 0x14
	uint8_t pad1[0x34 - 0x18];
};

class MovementErrorTracker
{
public:
	const MovementFrame* movementFrames;	// 0x00
	uint8_t pad8[0x2c - 0x08];
	float actorDimensionsRadius;	// 0x2c
	unsigned short frameCount;	// 0x30
	unsigned short headIndex;	// 0x32
	bool hasWrapped;	// 0x34

	bool IsActorStuck() const;
};

extern const float real_3e800000;

bool MovementErrorTracker::IsActorStuck() const
{
	if (hasWrapped)													// 106
	{
		unsigned short nextIndex = headIndex + 1;						// 108
		if (nextIndex >= frameCount)									// 109
			nextIndex = 0;											// 110

		NiPoint3A tailFrameLoc;
		NiPoint3A headFrameLoc;
		headFrameLoc.x = movementFrames[headIndex].locX;				// 112
		headFrameLoc.y = movementFrames[headIndex].locY;
		headFrameLoc.z = movementFrames[headIndex].locZ;
		tailFrameLoc.x = movementFrames[nextIndex].locX;				// 113
		tailFrameLoc.y = movementFrames[nextIndex].locY;
		tailFrameLoc.z = movementFrames[nextIndex].locZ;

		__m128 sum = _mm_load_ps(&tailFrameLoc.x);				// 114
		sum = _mm_sub_ps(sum, _mm_load_ps(&headFrameLoc.x));
		sum = _mm_mul_ps(sum, sum);
		__m128 shuf = _mm_shuffle_ps(sum, sum, 0x99);
		sum = _mm_add_ss(sum, shuf);
		shuf = _mm_shuffle_ps(shuf, shuf, 0x55);
		sum = _mm_add_ss(sum, shuf);
		const float sqDist = _mm_cvtss_f32(sum);

		const float radius = actorDimensionsRadius;					// 117
		const bool bStuck = radius * radius * real_3e800000 > sqDist;	// 117
		return bStuck;									// 121
	}
	return false;													// 120
}
}   // namespace ns_MovementErrorTracker_IsActorStuck

// @f4 0x14256ab30  bspathfinding/MovementError.cpp:164
namespace ns_MovementErrorTracker_Write {
class BSPathingStreamWrite
{
public:
    virtual void Dummy0();
    virtual void WriteFloat(float value);
};

class MovementErrorTracker
{
public:
    void MovementErrorTracker_WriteFrameBuffer(BSPathingStreamWrite* stream);
    void MovementErrorTracker_Write(BSPathingStreamWrite& stream);

    char pad[0x18];
    float f18, f1c, f20, f24, f28, f2c;
};

void MovementErrorTracker::MovementErrorTracker_Write(BSPathingStreamWrite& arStream)
{
    arStream.WriteFloat(f18);
    MovementErrorTracker_WriteFrameBuffer(&arStream);
    arStream.WriteFloat(f1c);
    arStream.WriteFloat(f20);
    arStream.WriteFloat(f24);
    arStream.WriteFloat(f28);
    arStream.WriteFloat(f2c);
}
}   // namespace ns_MovementErrorTracker_Write

// @f4 0x14256abb0  bspathfinding/MovementError.cpp:181
namespace ns_MovementErrorTracker_Read {
typedef uint64_t code_t(...);

void MovementErrorFrame_Read(uint64_t, uint64_t);
char BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize(int64_t *a1,uint32_t a2);

void MovementErrorTracker_Read(int64_t *self,int64_t *arStream)
{
  uint32_t u1;
  bool b2;
  uint32_t h8 [2];

  (**(code_t **)(*arStream + 8))(arStream,self + 3);
  (**(code_t **)(*arStream + 0x20))(arStream,h8);
  BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize(self,h8[0]);
  u1 = 0;
  for (; u1 < h8[0]; u1++)
  {
    MovementErrorFrame_Read((uint64_t)u1 * 0x34 + *self,(uint64_t)(arStream));
  }
  (**(code_t **)(*arStream + 8))(arStream,(int64_t)self + 0x1c);
  (**(code_t **)(*arStream + 8))(arStream,self + 4);
  (**(code_t **)(*arStream + 8))(arStream,(int64_t)self + 0x24);
  (**(code_t **)(*arStream + 8))(arStream,self + 5);
  (**(code_t **)(*arStream + 8))(arStream,(int64_t)self + 0x2c);
  *(short *)(self + 6) = (short)(int64_t)(*(float *)(self + 3) * 30.0f);
  b2 = ((uint32_t)(int64_t)(*(float *)(self + 3) * 30.0f) & 0xffff) == *(uint32_t *)(self + 2);
  ((fields::MovementErrorTracker *)self)->Buffering = b2;
  ((fields::MovementErrorTracker *)self)->ErrorFrameCurrentIndex = b2 ? 0 : (uint16_t)(*(uint32_t *)(self + 2) - 1);
  return;
}
}   // namespace ns_MovementErrorTracker_Read

// @f4 0x14256ae30  bspathfinding/MovementError.cpp:151
// Advances the 16-bit counter at +0x32; when it reaches the limit at +0x30 it wraps to 0 and sets the flag at +0x34.
void MovementErrorTracker_IncrementCurrentIndex(char* object)
{
    uint16_t& counter = *reinterpret_cast<uint16_t*>(object + 0x32);
    ++counter;
    if (counter >= *reinterpret_cast<uint16_t*>(object + 0x30)) {
        object[0x34] = 1;
        counter = 0;
    }
}

// @f4 0x14256ae50  bspathfinding/MovementError.cpp:197
namespace ns_MovementErrorTracker_WriteFrameBuffer {
class BSPathingStreamWrite {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteCount(uint32_t count);
};

struct RingItem {
    uint8_t unk00[0x34];
};

void MovementErrorFrame_Write(RingItem* item, BSPathingStreamWrite* stream);

struct MovementErrorTracker {
    void MovementErrorTracker_WriteFrameBuffer(BSPathingStreamWrite& stream);

    RingItem* Frames_pBuffer;
    uint64_t unk08;
    uint32_t Frames_iSize;
    uint8_t unk14[0x1c];
    uint16_t ErrorBufferSize;
    uint16_t ErrorFrameCurrentIndex;
    bool Buffering;
};

// Saves the items in order (from the ring start when wrapped).
void MovementErrorTracker::MovementErrorTracker_WriteFrameBuffer(BSPathingStreamWrite& arStream) {
    if (Buffering) {
        arStream.WriteCount(Frames_iSize);
        uint16_t first = ErrorFrameCurrentIndex;
        uint16_t index = first;
        do {
            MovementErrorFrame_Write(&Frames_pBuffer[index], &arStream);
            if (++index >= ErrorBufferSize) {
                index = 0;
            }
        } while (index != first);
    } else {
        uint32_t total = Frames_iSize;
        arStream.WriteCount(total);
        for (uint32_t i = 0; i < total; ++i) {
            MovementErrorFrame_Write(&Frames_pBuffer[i], &arStream);
        }
    }
}
}   // namespace ns_MovementErrorTracker_WriteFrameBuffer

// @f4 0x14256af60  bspathfinding/MovementError.cpp:253
namespace ns_MovementErrorFrame_Write {
class BSPathingStreamWrite
{
public:
    virtual void v0();
    virtual void WriteFloat(float value);
};

struct MovementErrorFrame
{
    float v[13];

    void MovementErrorFrame_Write(BSPathingStreamWrite& s);
};

void MovementErrorFrame::MovementErrorFrame_Write(BSPathingStreamWrite& arStream)
{
    arStream.WriteFloat(v[0]);
    arStream.WriteFloat(v[1]);
    arStream.WriteFloat(v[2]);
    arStream.WriteFloat(v[3]);
    arStream.WriteFloat(v[4]);
    arStream.WriteFloat(v[5]);
    arStream.WriteFloat(v[6]);
    arStream.WriteFloat(v[7]);
    arStream.WriteFloat(v[8]);
    arStream.WriteFloat(v[9]);
    arStream.WriteFloat(v[10]);
    arStream.WriteFloat(v[11]);
    arStream.WriteFloat(v[12]);
}
}   // namespace ns_MovementErrorFrame_Write

// @f4 0x14256b040  bspathfinding/MovementError.cpp:265
namespace ns_MovementErrorFrame_Read {
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void Read(float& arValue);

    void Read(NiPoint3& arPoint)
    {
        Read(arPoint.x);
        Read(arPoint.y);
        Read(arPoint.z);
    }
};

struct MovementErrorFrame
{
    void Read(BSPathingStreamRead& arStream);

    NiPoint3 PredictedLocation;
    NiPoint3 ActualLocation;
    NiPoint3 PredictedDisplacement;
    NiPoint3 ActualDisplacement;
    float fFrameDelta;
};

// Reads the four position/displacement vectors and frame delta from the pathing stream.
// src: PC_PDB_2019 0x14256b040
void MovementErrorFrame::Read(BSPathingStreamRead& arStream)
{
    arStream.Read(PredictedLocation);
    arStream.Read(ActualLocation);
    arStream.Read(PredictedDisplacement);
    arStream.Read(ActualDisplacement);
    arStream.Read(fFrameDelta);
}
}   // namespace ns_MovementErrorFrame_Read

// @f4 0x14256b110  bscore/BSTArray.inl:1352
struct Vector3 {
    float x, y, z;
    Vector3(const Vector3& other) : x(other.x), y(other.y), z(other.z) {}
};

struct MovementSample {
    Vector3 start, end;
    Vector3 linearMotion, angularMotion;
    float duration;
};

// src: reasoned from the movement history buffer that appends a sample
void ConstructMovementHistorySamples(BSTArrayHeapAllocator* storage, unsigned first, unsigned count,
                   const MovementSample& value)
{
    MovementSample* next = static_cast<MovementSample*>(storage->data) + first;
    for (unsigned index = 0; index < count; ++index, ++next)
        new (next) MovementSample(value);
}

// @f4 0x14256b370  bspathfinding/bspathingstream.h:122
namespace ns_BSPathingStreamRead_Read_MovementErrorFrame {
extern "C" void BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);
extern "C" void MovementErrorFrame_Read(void* item, void* arg);


struct Arr {
    void* data;
    uint32_t size;
};

extern "C" bool BSPathingStreamRead_Read_MovementErrorFrame(BSPathingStreamRead* self, Arr* arRetVal)
{
    uint32_t count;
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void (*GetCountFn)(BSPathingStreamRead*, uint32_t*);
    GetCountFn fn = reinterpret_cast<GetCountFn>(vtbl[4]);
    fn(self, &count);
    BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize(arRetVal, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            uint8_t* item = reinterpret_cast<uint8_t*>(arRetVal->data) + static_cast<uint64_t>(i) * 0x34;
            MovementErrorFrame_Read(item, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace ns_BSPathingStreamRead_Read_MovementErrorFrame

// @f4 0x14256b3d0  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_MovementErrorFrame {
extern "C" void MovementErrorFrame_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write_MovementErrorFrame(void* dst, uint8_t* arVal)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arVal + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            MovementErrorFrame_Write(*reinterpret_cast<uint8_t**>(arVal) + off, dst);
            off += 52;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace ns_BSPathingStreamWrite_Write_MovementErrorFrame

// @f4 0x14256b440  bscore/BSTArray.inl:43
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray: the shared heap block followed by the element count.
struct GenericArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;  // 0x10

    GenericArray* BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ctor();
};

// Constructor: an empty array.
GenericArray* GenericArray::BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ctor()
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ctor

// @f4 0x14256b600  bscore/BSTArray.inl:155
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_dtor {
struct MovementErrorFrame;  // MovementErrorFrame
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>
struct MovementErrorFrameArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void MovementErrorFrameArray::BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_dtor

// @f4 0x14256b6b0  bscore/BSTArray.inl:602
// A 52-byte array element; its fields are copied as 13 dwords.  src: reasoned (layout from the copy)
struct Item34 {
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0C;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
    uint32_t field1C;
    uint32_t field20;
    uint32_t field24;
    uint32_t field28;
    uint32_t field2C;
    uint32_t field30;
};

// A BSTArray of Item34 with the heap allocator: the block, then the element count.  src: reasoned (BSTArray layout)
struct Item34Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of item and returns its index.  src: reasoned (BSTArray push_back for 0x34-byte items)
uint32_t BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_Add(Item34Array* array, const Item34& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Item34));
    Item34* slot = static_cast<Item34*>(array->allocator.data) + index;
    new (slot) Item34(item);
    return index;
}

// @f4 0x14256b760  bscore/BSTArray.inl:584
extern void BSTArray_ConstructItems_MovementErrorFrame(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize34(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x34);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_MovementErrorFrame(fields, index, 1, value);
    }
    return index;
}

// @f4 0x14256b7d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_AddUninitialized {
struct MovementErrorFrame;  // MovementErrorFrame

// BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>
struct MovementErrorFrameArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t MovementErrorFrameArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 52  /* sizeof(MovementErrorFrame) */);
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14256b810  bscore/BSTArray.inl:1188
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_Clear {
struct MovementErrorFrame;  // MovementErrorFrame

// BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>
struct MovementErrorFrameArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void MovementErrorFrameArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_Clear

// @f4 0x14256b840  bscore/BSTArray.inl:1313
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ConstructDefaultItems {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern const NiPoint3 NiPoint3_INFINITY_POINT3;

struct MovementErrorFrame {
    NiPoint3 PredictedLocation, ActualLocation, PredictedDisplacement, ActualDisplacement;
    float fFrameDelta;

    MovementErrorFrame()
        : PredictedLocation(NiPoint3_INFINITY_POINT3), ActualLocation(NiPoint3_INFINITY_POINT3),
          PredictedDisplacement(NiPoint3_INFINITY_POINT3), ActualDisplacement(NiPoint3_INFINITY_POINT3), fFrameDelta(FLT_MAX) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x14256b840
void BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    MovementErrorFrame* next = static_cast<MovementErrorFrame*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) MovementErrorFrame;
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x14256b920  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x14256b9a0  bspathfinding/MovementError.h:173
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Src {
    Vec3 pos;
    Vec3 offset;
};

extern "C" void MovementErrorFrame_GetErrorDelta(Src* self, Vec3* out)
{
    out->x = self->pos.x;
    out->y = self->pos.y;
    out->z = self->pos.z;
    out->x -= self->offset.x;
    out->y -= self->offset.y;
    out->z -= self->offset.z;
}

// @f4 0x14256b9e0  bspathfinding/bspathingstream.h:69
// src: reasoned name

void MovementErrorFrame_Read(void*, void*);

bool BSPathingStream_Trait_MovementErrorFrame_Read(char* rcx, char* rdx)
{
    MovementErrorFrame_Read(rdx, rcx);
    return 1;
}

// @f4 0x14256ba00  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_Read_MovementErrorFrame {
extern "C" void BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);
extern "C" void MovementErrorFrame_Read(void* item, void* arg);

struct BSPathingStreamRead {
    void* vtable;
};

struct Arr {
    void* data;
    uint32_t size;
};

extern "C" bool BSPathingStream_Trait_Read_MovementErrorFrame(BSPathingStreamRead* self, Arr* arRetVal)
{
    uint32_t count;
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void (*GetCountFn)(BSPathingStreamRead*, uint32_t*);
    GetCountFn fn = reinterpret_cast<GetCountFn>(vtbl[4]);
    fn(self, &count);
    BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize(arRetVal, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            uint8_t* item = reinterpret_cast<uint8_t*>(arRetVal->data) + static_cast<uint64_t>(i) * 0x34;
            MovementErrorFrame_Read(item, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_MovementErrorFrame

// @f4 0x14256ba60  bscore/BSTArray.inl:451
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 52);
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14256baa0  bscore/BSTArray.inl:380
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize {
struct MovementErrorFrame;  // MovementErrorFrame
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>
struct MovementErrorFrameArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool MovementErrorFrameArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 52  /* sizeof(MovementErrorFrame) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 52  /* sizeof(MovementErrorFrame) */);
        }
        if (result) {
            BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize

// @f4 0x14256bb40  bspathfinding/bspathingstream.h:64
// src: reasoned name

void MovementErrorFrame_Write(void*, void*);

bool BSPathingStream_Trait_MovementErrorFrame_Write(char* rcx, char* rdx)
{
    MovementErrorFrame_Write(rdx, rcx);
    return 1;
}

// @f4 0x14256bb60  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_Write_MovementErrorFrame {
// A 52-byte record holding thirteen floating-point channel values.
struct ChannelRecord {
    float channel[13];
};

// A list of records, with the data buffer and the number of valid entries.
struct RecordList {
    ChannelRecord* data; // 0x00
    uint32_t unk08;      // 0x08
    uint32_t unk0c;      // 0x0c
    uint32_t count;      // 0x10
};

// A destination that receives the channel values through a virtual interface.
struct BSPathingStreamWrite {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void prepare(uint32_t count) = 0;
};

void MovementErrorFrame_Write(ChannelRecord* record, BSPathingStreamWrite* sink);

// Copies every record of the list into the sink.
bool BSPathingStream_Trait_Write_MovementErrorFrame(BSPathingStreamWrite* arStream, RecordList* arVal) {
    uint32_t count = arVal->count;
    arStream->prepare(count);
    if (count == 0) {
        return true;
    }
    for (uint32_t i = 0; i < count; ++i) {
        MovementErrorFrame_Write(&arVal->data[i], arStream);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_MovementErrorFrame
