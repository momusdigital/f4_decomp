// Functions of bspathfinding/IMovementState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <string.h>
#include <stdint.h>
#include "shared/Color.h"
#include "BSPathingLocation.h"
#include "IMovementInterface.h"
#include "NiTransform.h"

// @f4 0x1424cb200  bspathfinding/IMovementState.cpp:78
namespace ns_IMovementState_GetDirectionVector {
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;
extern "C" void MovementUtils_ComputeDirectionVector(void* a, void* b, void* c, uint8_t d);

struct IMovementState {
    virtual void vf00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles(void* out);
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation(void* out);
};

extern "C" void IMovementState_GetDirectionVector(IMovementState* self, void* arRetVector, bool abHeadingOnly)
{
    float a = NiPoint3_ZERO;
    float b = NiPoint3_ZERO_y;
    float c = NiPoint3_ZERO_z;
    float actorOrient[3];
    actorOrient[0] = a;
    actorOrient[1] = b;
    actorOrient[2] = c;
    self->DoGetEulerAngles(actorOrient);

    float a2 = NiPoint3_ZERO;
    float b2 = NiPoint3_ZERO_y;
    float c2 = NiPoint3_ZERO_z;
    float movementOrient[3];
    movementOrient[0] = a2;
    movementOrient[1] = b2;
    movementOrient[2] = c2;
    self->DoGetMovementRotation(movementOrient);

    MovementUtils_ComputeDirectionVector(actorOrient, movementOrient, arRetVector, abHeadingOnly);
}
}   // namespace ns_IMovementState_GetDirectionVector

// @f4 0x1424cb2c0  bspathfinding/IMovementState.cpp:90
namespace ns_IMovementState_GetDirectionAngles {
struct PackedRow {
  __m128 lanes;
  PackedRow() {}
  PackedRow(__m128 v) : lanes(v) {}
  PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
  template <int N> PackedRow splat() const {
    return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N));
  }
};

struct PackedBasis {
  PackedRow x, y, z;
};
struct NiPoint4 {
  float x, y, z, w;
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 rows[3];
  bool ToEulerAnglesZXY(float &, float &, float &) const;
  void FromEulerAnglesZXY(float z, float x, float y);
  PackedBasis multiply(const NiMatrix3 &base) const {
    PackedBasis result;
    PackedRow baseX = _mm_load_ps(&base.rows[0].x);
    PackedRow baseY = _mm_load_ps(&base.rows[1].x);
    PackedRow baseZ = _mm_load_ps(&base.rows[2].x);
    PackedRow rowX = _mm_load_ps(&rows[0].x);
    PackedRow rowY = _mm_load_ps(&rows[1].x);
    PackedRow splatxx = rowX.splat<0>();
    PackedRow splatxy = rowX.splat<1>();
    PackedRow splatxz = rowX.splat<2>();
    PackedRow xx = baseX * splatxx;
    PackedRow xy = baseY * splatxy;
    PackedRow xz = baseZ * splatxz;
    result.x = _mm_add_ps(_mm_add_ps(xx.lanes, xy.lanes), xz.lanes);
    PackedRow yx = baseX * rowY.splat<0>();
    PackedRow yy = baseY * rowY.splat<1>();
    PackedRow yz = baseZ * rowY.splat<2>();
    result.y = _mm_add_ps(_mm_add_ps(yx.lanes, yy.lanes), yz.lanes);
    PackedRow rowZ = _mm_load_ps(&rows[2].x);
    PackedRow zx = baseX * rowZ.splat<0>();
    PackedRow zy = baseY * rowZ.splat<1>();
    PackedRow zz = baseZ * rowZ.splat<2>();
    result.z = _mm_add_ps(_mm_add_ps(zx.lanes, zy.lanes), zz.lanes);
    return result;
  }
  void set(const PackedBasis &basis) {
    rows[0].x = basis.x.lanes.m128_f32[0];
    rows[0].y = basis.x.lanes.m128_f32[1];
    rows[0].z = basis.x.lanes.m128_f32[2];
    rows[0].w = basis.x.lanes.m128_f32[3];
    rows[1].x = basis.y.lanes.m128_f32[0];
    rows[1].y = basis.y.lanes.m128_f32[1];
    rows[1].z = basis.y.lanes.m128_f32[2];
    rows[1].w = basis.y.lanes.m128_f32[3];
    rows[2].x = basis.z.lanes.m128_f32[0];
    rows[2].y = basis.z.lanes.m128_f32[1];
    rows[2].z = basis.z.lanes.m128_f32[2];
    rows[2].w = basis.z.lanes.m128_f32[3];
  }
};

struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
extern const NiPoint3 NiPoint3_ZERO;
struct IMovementState {
  virtual ~IMovementState();
  virtual unsigned DoGetNumericID() const = 0;
  virtual void DoGetPathingLocation(BSPathingLocation &) const = 0;
  virtual void DoGetLocation(NiPoint3 &) const = 0;
  virtual void DoGetEulerAngles(NiPoint3 &) const = 0;
  virtual float DoGetMovementSpeed() const = 0;
  virtual float DoGetAnimationSpeed() const = 0;
  virtual float DoGetCurrentSpeed() const = 0;
  virtual void DoGetRotationSpeed(NiPoint3 &) const = 0;
  virtual void DoGetMovementRotation(NiPoint3 &) const = 0;
    void GetDirectionAngles(NiPoint3 &angles, bool yawOnly) const;
};
void IMovementState::GetDirectionAngles(NiPoint3 &arAngles,
                   bool abHeadingOnly) const {
  arAngles = NiPoint3_ZERO;
  NiPoint3 actorOrient_WS = NiPoint3_ZERO;
  DoGetEulerAngles(actorOrient_WS);
  NiPoint3 movementOrient_BS = NiPoint3_ZERO;
  if (!abHeadingOnly || DoGetMovementSpeed() >= 5.0f)
    DoGetMovementRotation(movementOrient_BS);
  if (abHeadingOnly) {
    arAngles.z = actorOrient_WS.z + movementOrient_BS.z;
  } else {
    NiMatrix3 actorRot, movementRot, rot;
    actorRot.FromEulerAnglesZXY(actorOrient_WS.z, actorOrient_WS.x, actorOrient_WS.y);
    movementRot.FromEulerAnglesZXY(movementOrient_BS.z, movementOrient_BS.x, movementOrient_BS.y);
    rot.set(movementRot.multiply(actorRot));
    rot.ToEulerAnglesZXY(arAngles.z, arAngles.x, arAngles.y);
  }
}
}   // namespace ns_IMovementState_GetDirectionAngles

// @f4 0x1424cb530  bspathfinding/IMovementState.cpp:113
namespace ns_IMovementState_GetMovementHeading {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct IMovementState {
    virtual void v0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles(Vec3*);
    virtual float DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation(Vec3*);
    float GetMovementHeading();
};

float IMovementState::GetMovementHeading() {
    Vec3 movementAngle;
    movementAngle.x = NiPoint3_ZERO;
    movementAngle.y = NiPoint3_ZERO_y;
    movementAngle.z = NiPoint3_ZERO_z;
    if (DoGetMovementSpeed() >= 5.0f) {
        DoGetMovementRotation(&movementAngle);
    }
    Vec3 eulerAngle;
    DoGetEulerAngles(&eulerAngle);
    return eulerAngle.z + movementAngle.z;
}
}   // namespace ns_IMovementState_GetMovementHeading

// @f4 0x1424cb5b0  bspathfinding/IMovementState.cpp:30
namespace ns_IMovementState_GetRotation {
struct Point {
    float x;
    float y;
    float z;
};

struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void GetPoint(Point* point);
    void GetRotation(void* target);
};

void MovementUtils_ComputeRotationFromEulerAngles(float z, float x, float y, void* target);

// Reads the object's point (its fifth virtual function) and hands z, x and y with the target to MovementUtils_ComputeRotationFromEulerAngles.
void IMovementState::GetRotation(void* arRetRotation)
{
    Point euler;
    GetPoint(&euler);
    MovementUtils_ComputeRotationFromEulerAngles(euler.z, euler.x, euler.y, arRetRotation);
}
}   // namespace ns_IMovementState_GetRotation

// @f4 0x1424cb5f0  bspathfinding/IMovementState.cpp:40
namespace ns_IMovementState_GetTransform {
// Interface whose first three virtual slots are not used by this function.
class IMovementState {
public:
    virtual void Slot0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void FillPosition(float* vector);
    virtual void FillDirection(float* vector);
};

struct NiTransform {
    unsigned char prefix[0x30];
    float position[3];
    float m_fScale;
};

void MovementUtils_ComputeRotationFromEulerAngles(float first, float second, float third, NiTransform* target);

// Reads the position into the target, takes the direction from the source, passes both on, and sets the target's scale to one.
void IMovementState_GetTransform(IMovementState* source, NiTransform* arRetTransform)
{
    float direction[3];
    source->FillPosition(arRetTransform->position);
    source->FillDirection(direction);
    MovementUtils_ComputeRotationFromEulerAngles(direction[2], direction[0], direction[1], arRetTransform);
    arRetTransform->m_fScale = 1.0f;
}
}   // namespace ns_IMovementState_GetTransform

// @f4 0x1424cb650  bspathfinding/IMovementState.cpp:53
namespace ns_IMovementState_GetCCRotation {
extern const __m128 xmm_80000000800000008000000080000000;   // -0.0f in every lane
extern const __m128 DirectX_g_XMIdentityR2;   // (0.0f, 0.0f, 1.0f, 0.0f)
extern const __m128 DirectX_g_XMNegateX;   // (-1.0f, 1.0f, 1.0f, 1.0f)

namespace DirectX
{
    void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

// src: PDB 1.10.155
struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

// src: PDB 1.10.155
struct NiMatrix3
{
    NiPoint4 m_pEntry[3];
};

// The movement state's vtable as this function dispatches it; slot 4 (+0x20) is DoGetEulerAngles.
// src: PDB 1.10.155
struct IMovementState
{
    virtual ~IMovementState();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void DoGetEulerAngles(NiPoint3& arEulerAngles) const;
    void GetCCRotation(NiMatrix3& arRetRotation) const;
};


// src: PC_PDB_2019 0x1424cb650
void IMovementState::GetCCRotation(NiMatrix3& arRetRotation) const
{
    NiPoint3 euler;
    DoGetEulerAngles(euler);

    float fSinZ;
    float fCosZ;
    DirectX::XMScalarSinCos(&fSinZ, &fCosZ, -euler.z);

    __m128 kRow0 = _mm_unpacklo_ps(_mm_set_ss(fCosZ), _mm_set_ss(fSinZ));
    __m128 kRow1 = _mm_mul_ps(_mm_shuffle_ps(kRow0, kRow0, 0xE1), DirectX_g_XMNegateX);
    __m128 kRow2 = DirectX_g_XMIdentityR2;

    _mm_store_ps(&arRetRotation.m_pEntry[0].x, kRow0);
    _mm_store_ps(&arRetRotation.m_pEntry[1].x, kRow1);
    _mm_store_ps(&arRetRotation.m_pEntry[2].x, kRow2);
}
}   // namespace ns_IMovementState_GetCCRotation

// @f4 0x1424cb6d0  bspathfinding/IMovementState.cpp:64
namespace ns_IMovementState_GetCCTransform {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Fill(void* target);
    void GetCCTransform(NiTransform* record);
};

void IMovementState_GetCCRotation(IMovementState* object, void* record);

// Lets the object fill the record's part at +0x30, completes the record with IMovementState_GetCCRotation and sets its float at
// +0x3C to 1.
void IMovementState::GetCCTransform(NiTransform* arRetTransform)
{
    Fill(reinterpret_cast<char*>(arRetTransform) + 0x30);
    IMovementState_GetCCRotation(this, arRetTransform);
    arRetTransform->m_fScale = 1.0f;
}
}   // namespace ns_IMovementState_GetCCTransform

// @f4 0x1424cb710  bspathfinding/IMovementState.cpp:125
namespace ns_IMovementState_GetMinSpeed {
struct MovementSpeedData {
    float speeds[28];

    MovementSpeedData() {
        for (int i = 0; i < 28; ++i) {
            speeds[i] = 0.0f;
        }
    }
};

struct IMovementState {
    virtual void VFunc00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual bool DoGetMovementSpeeds(MovementSpeedData& outData) const;

    float GetMinSpeed() const;
};

// src: PC_PDB_2019 0x1424cb710
float IMovementState::GetMinSpeed() const
{
    MovementSpeedData maxSpeeds;
    if (DoGetMovementSpeeds(maxSpeeds)) {
        return maxSpeeds.speeds[9];
    }
    return 0.0f;
}
}   // namespace ns_IMovementState_GetMinSpeed

// @f4 0x1424cb760  bspathfinding/IMovementState.cpp:139
namespace ns_IMovementState_GetMaxSpeed {
struct MovementSpeeds
{
    float values[28];
    MovementSpeeds() { for (int i = 0; i < 28; i++) values[i] = 0.0f; }
};

class IMovementInterface
{
public:
    virtual void v00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual bool GetMaxSpeeds(MovementSpeeds& speeds) const;   // 0x50
};

struct IMovementState : IMovementInterface
{
    float GetMaxSpeed() const;
};

// src: PC_PDB_2019 0x1424cb760
float IMovementState::GetMaxSpeed() const
{
    MovementSpeeds maxSpeeds;
    if (GetMaxSpeeds(maxSpeeds))
        return maxSpeeds.values[10];
    return 0.0f;
}
}   // namespace ns_IMovementState_GetMaxSpeed

// @f4 0x1424cb7b0  bspathfinding/IMovementState.cpp:152
namespace ns_IMovementState_GetMaxRotationSpeed {
struct ColorChannel
{
    float samples[4];
};

struct MaxSpeeds
{
    static const size_t channelsOffset = 0x40;

    const ColorChannel* Channels() const
    {
        return reinterpret_cast<const ColorChannel*>(reinterpret_cast<const char*>(this) + channelsOffset);
    }

    void Sample(uint32_t index, Color& color) const
    {
        const ColorChannel* channels = Channels();
        memcpy(&color.red, &channels[0].samples[index], sizeof(float));
        memcpy(&color.green, &channels[1].samples[index], sizeof(float));
        memcpy(&color.blue, &channels[2].samples[index], sizeof(float));
    }
};

struct IMovementState
{
    typedef bool (*EndpointQuery)(const IMovementState*);
    typedef float (*ValueQuery)(const IMovementState*);
    static const size_t endpointSlot = 31;
    static const size_t valueSlot = 5;

    const void* const* dispatch;

    float Value() const
    {
        return reinterpret_cast<ValueQuery>(dispatch[valueSlot])(this);
    }

    void IMovementState_GetMaxRotationSpeed(const MaxSpeeds& ramp, Color& output) const;
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
void MovementUtils_GetMaxRotationSpeedFromSpeed(float value, const MaxSpeeds& ramp, Color& output);

void IMovementState::IMovementState_GetMaxRotationSpeed(const MaxSpeeds& arMaxSpeeds, Color& arMaxRotationSpeed) const
{
    const void* const* operations = dispatch;
    arMaxRotationSpeed.red = NiPoint3_ZERO;
    arMaxRotationSpeed.green = NiPoint3_ZERO_y;
    arMaxRotationSpeed.blue = NiPoint3_ZERO_z;
    if (reinterpret_cast<EndpointQuery>(operations[endpointSlot])(this))
        arMaxSpeeds.Sample(3, arMaxRotationSpeed);
    else if (Value() >= 5.0f)
        return MovementUtils_GetMaxRotationSpeedFromSpeed(Value(), arMaxSpeeds, arMaxRotationSpeed);
    else
        arMaxSpeeds.Sample(0, arMaxRotationSpeed);
}
}   // namespace ns_IMovementState_GetMaxRotationSpeed

// @f4 0x1424cba60  bspathfinding/IMovementState.cpp:260
// src: reasoned name (Havok behavior predicate wrapper); lets the object fill
// a value buffer, then validates that value against a reference.

extern "C" bool MovementUtils_CanStrafe(const void* value);

struct ValueOwner
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual bool Check(void* value) const;  // 0x50
};

bool IMovementState_CanStrafe(ValueOwner* self)
{
    unsigned long buffer[0x1c];
    __stosd(buffer, 0, 0x1c);
    if (self->Check(buffer) && MovementUtils_CanStrafe(buffer))
        return true;
    return false;
}

// @f4 0x1424cbac0  bspathfinding/IMovementState.cpp:267
namespace ns_IMovementState_RequestedMoving {
extern const float real_40a00000;  // a float threshold

struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual float GetValue();
    bool RequestedMoving();
};

// Answers whether the value the object reports (its virtual function at +0x28) reaches the threshold real_40a00000.
bool IMovementState::RequestedMoving()
{
    return GetValue() >= real_40a00000;
}
}   // namespace ns_IMovementState_RequestedMoving

// @f4 0x1424cbae0  bspathfinding/IMovementState.cpp:273
namespace ns_IMovementState_CurrentlyMoving {
extern const float real_40a00000;  // a float threshold

struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual float GetValue();
    bool CurrentlyMoving();
};

// Answers whether the value the object reports (its virtual function at +0x38) reaches the threshold real_40a00000.
bool IMovementState::CurrentlyMoving()
{
    return GetValue() >= real_40a00000;
}
}   // namespace ns_IMovementState_CurrentlyMoving

// @f4 0x1424cbb00  bspathfinding/IMovementState.cpp:280
namespace ns_IMovementState_CanMoveBackwards {
namespace Movement {
    // LoadMaxSpeeds reads seven groups of four floats. ModifyRunTranslationSpeeds
    // uses columns 1 and 2 for walk and run in the four translation directions.
    struct MaxSpeeds {
        enum { backwards = 3, walk = 1, run = 2 };
        MaxSpeeds() {
            for (unsigned direction = 0; direction < 7; ++direction)
                for (unsigned gait = 0; gait < 4; ++gait)
                    speed[direction][gait] = 0.0f;
        }
        float speed[7][4];
    };
}


// The Actor and MovementStateTweener interface tables establish the order.
// The two scalar query names below give their slot rather than guessing units.
struct IMovementState : IMovementInterface {
    virtual uint32_t QueryFormID() const = 0;
    virtual void QueryPathingLocation(BSPathingLocation&) const = 0;
    virtual void DoGetLocation(NiPoint3&) const = 0;
    virtual void DoGetEulerAngles(NiPoint3&) const = 0;
    virtual float DoGetMovementSpeed() const = 0;
    virtual float QueryScalar06() const = 0;
    virtual float QueryScalar07() const = 0;
    virtual void DoGetRotationSpeed(NiPoint3&) const = 0;
    virtual void DoGetMovementRotation(NiPoint3&) const = 0;
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds&) const = 0;

    bool CanMoveBackwards() const;
};

// src: PC_PDB_2019 0x1424cbb00
bool IMovementState::CanMoveBackwards() const
{
    Movement::MaxSpeeds maxSpeeds;
    return DoGetCurrentMaxSpeeds(maxSpeeds) &&
        (maxSpeeds.speed[Movement::MaxSpeeds::backwards][Movement::MaxSpeeds::walk] >= 5.0f ||
         maxSpeeds.speed[Movement::MaxSpeeds::backwards][Movement::MaxSpeeds::run] >= 5.0f);
}
}   // namespace ns_IMovementState_CanMoveBackwards

// @f4 0x1424cbb70  bspathfinding/IMovementState.cpp:295
namespace ns_IMovementState_IsCharacterStateGroundBased {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual uint32_t GetState();
    bool IsCharacterStateGroundBased();
};

// Answers whether the state the object reports (its virtual function at +0xA8) is at most 2.
bool IMovementState::IsCharacterStateGroundBased()
{
    return GetState() <= 2;
}
}   // namespace ns_IMovementState_IsCharacterStateGroundBased

// @f4 0x1424cbb90  bspathfinding/IMovementState.cpp:288
namespace ns_IMovementState_CanMoveVertical {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual int32_t GetState();
    bool CanMoveVertical();
};

// Answers whether the state the object reports (its virtual function at +0xA8) is between 3 and 6.
bool IMovementState::CanMoveVertical()
{
    int32_t state = GetState();
    return state >= 3 && state <= 6;
}
}   // namespace ns_IMovementState_CanMoveVertical

// @f4 0x1424cbbc0  bspathfinding/IMovementState.cpp:305
namespace ns_IMovementState_NormalizeSpeed {
struct MaxSpeeds {
    uint32_t unk00[0x1c];
};

struct IMovementState {
    virtual void unk00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual bool DoGetCurrentMaxSpeeds(MaxSpeeds* result);
    float NormalizeSpeed(float value);
};

float MovementUtils_NormalizeSpeed(float value, MaxSpeeds* result);

float IMovementState::NormalizeSpeed(float afSpeed)
{
    MaxSpeeds maxSpeeds;
    for (uint32_t i = 0; i < 0x1c; ++i)
        maxSpeeds.unk00[i] = 0;

    if (DoGetCurrentMaxSpeeds(&maxSpeeds))
        return MovementUtils_NormalizeSpeed(afSpeed, &maxSpeeds);
    return 0.0f;
}
}   // namespace ns_IMovementState_NormalizeSpeed

// @f4 0x1424cbc30  bspathfinding/IMovementState.cpp:320
// IMovementState_DenormalizeSpeed: evaluates a value at a_time from the object's curve: fills a zeroed curve
// description (slot 10) and, when that succeeds, samples it with the object's mode flag
// (slot 31); returns 0 otherwise.

struct CurveInfo
{
    unsigned int data[0x1c];
};

float MovementUtils_DenormalizeSpeed(float a_time, CurveInfo* a_info, bool a_mode);

class CurveSource
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual bool GetCurveInfo(CurveInfo* a_info);
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual bool GetMode();

    float IMovementState_DenormalizeSpeed(float a_time);
};

float CurveSource::IMovementState_DenormalizeSpeed(float a_time)
{
    CurveInfo info;
    __stosd(reinterpret_cast<unsigned long*>(info.data), 0, 0x1c);
    float value;
    if (GetCurveInfo(&info)) {
        value = MovementUtils_DenormalizeSpeed(a_time, &info, GetMode());
    } else {
        value = 0.0f;
    }
    return value;
}

// @f4 0x1424cbcb0  bspathfinding/IMovementState.cpp:331
namespace ns_IMovementState_DenormalizeMaxRotationSpeed {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct IMovementState {
    void** vtable;
};


struct MaxSpeeds {
    uint32_t data[28];
};

void MovementUtils_GetMaxRotationSpeedFromNormalizedSpeed(float value, MaxSpeeds* scratch, NiPoint3* out);

void IMovementState_DenormalizeMaxRotationSpeed(IMovementState* self, float afSpeedC, NiPoint3& arOutMaxRotationSpeed)
{
    MaxSpeeds maxSpeeds;
    for (int i = 0; i < 28; i++) {
        maxSpeeds.data[i] = 0;
    }
    arOutMaxRotationSpeed.x = NiPoint3_ZERO;
    arOutMaxRotationSpeed.y = NiPoint3_ZERO_y;
    arOutMaxRotationSpeed.z = NiPoint3_ZERO_z;
    bool ok = ((bool (*)(IMovementState*, MaxSpeeds*))self->vtable[10])(self, &maxSpeeds);
    if (ok) {
        MovementUtils_GetMaxRotationSpeedFromNormalizedSpeed(afSpeedC, &maxSpeeds, &arOutMaxRotationSpeed);
    }
}
}   // namespace ns_IMovementState_DenormalizeMaxRotationSpeed

// @f4 0x1424cbd50  bspathfinding/IMovementState.cpp:343
namespace ns_IMovementState_DenormalizeAcceleration {
struct MaxSpeeds {
    uint32_t unk00[0x1c];
};

struct IMovementState {
    virtual void unk00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual bool DoGetCurrentMaxSpeeds(MaxSpeeds* result);
    float DenormalizeAcceleration(float value);
};

float MovementUtils_DenormalizeAcceleration(float value, MaxSpeeds* result);

float IMovementState::DenormalizeAcceleration(float afAcceleration)
{
    MaxSpeeds maxSpeeds;
    for (uint32_t i = 0; i < 0x1c; ++i)
        maxSpeeds.unk00[i] = 0;

    if (DoGetCurrentMaxSpeeds(&maxSpeeds))
        return MovementUtils_DenormalizeAcceleration(afAcceleration, &maxSpeeds);
    return 0.0f;
}
}   // namespace ns_IMovementState_DenormalizeAcceleration

// @f4 0x1424cbdc0  bspathfinding/IMovementState.cpp:358
namespace ns_IMovementState_NormalizeAngleAcceleration {
struct MaxSpeeds
{
    uint32_t words[28];
};

struct Target;

float MovementUtils_NormalizeAngleAcceleration(float first, float value, MaxSpeeds* data);

class IMovementState
{
public:
    virtual void v0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual float GetTarget();      // slot 5 (+0x28)
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual bool Fill(MaxSpeeds* data);    // slot 10 (+0x50)

    float IMovementState_NormalizeAngleAcceleration(float value);
};

float IMovementState::IMovementState_NormalizeAngleAcceleration(float afAcceleration)
{
    MaxSpeeds maxSpeeds;
    for (int i = 0; i < 28; ++i) maxSpeeds.words[i] = 0;
    if (Fill(&maxSpeeds))
        return MovementUtils_NormalizeAngleAcceleration(GetTarget(), afAcceleration, &maxSpeeds);
    return 0.0f;
}
}   // namespace ns_IMovementState_NormalizeAngleAcceleration

// @f4 0x1424cbe40  bspathfinding/IMovementState.cpp:373
namespace ns_IMovementState_DenormalizeAngleAcceleration {
namespace Movement
{
struct MaxSpeeds
{
    float values[28];
    MaxSpeeds() { for (int i = 0; i < 28; i++) values[i] = 0.0f; }
};
}

namespace MovementUtils
{
float DenormalizeAngleAcceleration(float afValue, float afAcceleration, const Movement::MaxSpeeds& maxSpeeds);
}

class IMovementInterface
{
public:
    virtual void v00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual float GetAngleValue() const;   // 0x28
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual bool GetMaxSpeeds(Movement::MaxSpeeds& speeds) const;   // 0x50
};

struct IMovementState : IMovementInterface
{
    float DenormalizeAngleAcceleration(float afAcceleration) const;
};

// src: PC_PDB_2019 0x1424cbe40
float IMovementState::DenormalizeAngleAcceleration(float afAcceleration) const
{
    Movement::MaxSpeeds maxSpeeds;
    if (GetMaxSpeeds(maxSpeeds))
        return MovementUtils::DenormalizeAngleAcceleration(GetAngleValue(), afAcceleration, maxSpeeds);
    return 0.0f;
}
}   // namespace ns_IMovementState_DenormalizeAngleAcceleration

// @f4 0x1424cbec0  bspathfinding/IMovementState.cpp:389
namespace ns_NullMovementState_DoGetNumericID {
class NullMovementState;

int NullMovementState_DoGetNumericID(const NullMovementState*)
{
    return 0;
}
}   // namespace ns_NullMovementState_DoGetNumericID

// @f4 0x1424cbed0  bspathfinding/IMovementState.cpp:397
namespace ns_NullMovementState_DoGetPathingLocation {
struct NullMovementState;

// src: RTTI (slot 2 of NullMovementState's vtable); the function's name is not known. It does nothing (an empty virtual function).
void NullMovementState_DoGetPathingLocation(NullMovementState* object)
{
}
}   // namespace ns_NullMovementState_DoGetPathingLocation

// @f4 0x1424cbee0  bspathfinding/IMovementState.cpp:404
namespace ns_NullMovementState_DoGetLocation {
struct NullMovementState;
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

void NullMovementState_DoGetLocation(const NullMovementState* unused_rcx, float* arRetLocation)
{
    float val0 = NiPoint3_ZERO;
    arRetLocation[0] = val0;
    float val1 = NiPoint3_ZERO_y;
    arRetLocation[1] = val1;
    float val2 = NiPoint3_ZERO_z;
    arRetLocation[2] = val2;
}
}   // namespace ns_NullMovementState_DoGetLocation

// @f4 0x1424cbf10  bspathfinding/IMovementState.cpp:412
namespace ns_NullMovementState_DoGetEulerAngles {
// src: RTTI
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern NiPoint3 NiPoint3_ZERO; // the stored point

struct NullMovementState
{
    void NullMovementState_DoGetEulerAngles(NiPoint3& point) const;
};

// Copies the stored point out.
void NullMovementState::NullMovementState_DoGetEulerAngles(NiPoint3& arRetEulerAngles) const
{
    arRetEulerAngles = NiPoint3_ZERO;
}
}   // namespace ns_NullMovementState_DoGetEulerAngles

// @f4 0x1424cbf40  bspathfinding/IMovementState.cpp:420
float NullMovementState_DoGetMovementSpeed()
{
    return 0.0f;
}

// @f4 0x1424cbf50  bspathfinding/IMovementState.cpp:428
// Always returns zero.
float NullMovementState_DoGetAnimationSpeed()
{
    return 0.0f;
}

// @f4 0x1424cbf60  bspathfinding/IMovementState.cpp:436
float NullMovementState_DoGetCurrentSpeed()
{
    return 0.0f;
}

// @f4 0x1424cbf70  bspathfinding/IMovementState.cpp:444
namespace ns_NullMovementState_DoGetRotationSpeed {
struct NullMovementState;
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

void NullMovementState_DoGetRotationSpeed(const NullMovementState* unused_rcx, float* arOutRotationSpeed)
{
    float val0 = NiPoint3_ZERO;
    arOutRotationSpeed[0] = val0;
    float val1 = NiPoint3_ZERO_y;
    arOutRotationSpeed[1] = val1;
    float val2 = NiPoint3_ZERO_z;
    arOutRotationSpeed[2] = val2;
}
}   // namespace ns_NullMovementState_DoGetRotationSpeed

// @f4 0x1424cbfa0  bspathfinding/IMovementState.cpp:452
struct NullMovementState;

// src: RTTI (slot 9 of NullMovementState's vtable); the function's name is not known. It does nothing (an empty virtual function).
void NullMovementState_DoGetMovementRotation(NullMovementState* object)
{
}

// @f4 0x1424cbfb0  bspathfinding/IMovementState.cpp:460
namespace ns_NullMovementState_DoGetCurrentMaxSpeeds {
class NullMovementState;

bool NullMovementState_DoGetCurrentMaxSpeeds(const NullMovementState*)
{
    return false;
}
}   // namespace ns_NullMovementState_DoGetCurrentMaxSpeeds

// @f4 0x1424cbfc0  bspathfinding/IMovementState.cpp:468
float NullMovementState_DoGetMovementRadius()
{
    return 0.0f;
}

// @f4 0x1424cbfd0  bspathfinding/IMovementState.cpp:476
float NullMovementState_DoGetMovementWidth()
{
    return 0.0f;
}

// @f4 0x1424cbfe0  bspathfinding/IMovementState.cpp:484
// Always returns zero.
float NullMovementState_DoGetMovementLength()
{
    return 0.0f;
}

// @f4 0x1424cbff0  bspathfinding/IMovementState.cpp:492
float NullMovementState_DoGetMovementHeight()
{
    return 0.0f;
}

// @f4 0x1424cc000  bspathfinding/IMovementState.cpp:500
float NullMovementState_DoGetMovementPitch()
{
    return 0.0f;
}

// @f4 0x1424cc010  bspathfinding/IMovementState.cpp:508
float NullMovementState_DoGetLookingHeight()
{
    return 0.0f;
}

// @f4 0x1424cc020  bspathfinding/IMovementState.cpp:516
// Always returns zero.
float NullMovementState_DoGetPathingRadius()
{
    return 0.0f;
}

// @f4 0x1424cc030  bspathfinding/IMovementState.cpp:525
namespace ns_NullMovementState_DoMakeDefaultMovementParameters {
class NullMovementState;

bool NullMovementState_DoMakeDefaultMovementParameters(const NullMovementState*)
{
    return false;
}
}   // namespace ns_NullMovementState_DoMakeDefaultMovementParameters

// @f4 0x1424cc040  bspathfinding/IMovementState.cpp:533
namespace ns_NullMovementState_DoGetDefaultMovementParameters {
extern int defaultMovementParametersS_uiRefCount;
extern int defaultMovementParametersS_MaxRotationSpeedMult_x;
extern int defaultMovementParametersS_MaxRotationSpeedMult_y;
extern int defaultMovementParametersS_MaxRotationSpeedMult_z;
extern int defaultMovementParametersS_fMaxSpeed;
extern int defaultMovementParametersS_fAcceleration;
extern int defaultMovementParametersS_fDeceleration;
extern int defaultMovementParametersS_fAngleAcceleration;
extern int S4_IMovementState;
extern unsigned char MovementParameters_vftable[];
extern void* defaultMovementParametersS;
void* atexit_atonexit(void (*)());
void atexit_NullMovementState_DoGetDefaultMovementParameters_defaultMovementParametersS();

void* NullMovementState_DoGetDefaultMovementParameters()
{
    if ((S4_IMovementState & 1) == 0)
    {
        defaultMovementParametersS_uiRefCount = 0;
        S4_IMovementState = S4_IMovementState | 1;
        defaultMovementParametersS_MaxRotationSpeedMult_x = 0x3f800000;
        defaultMovementParametersS_MaxRotationSpeedMult_y = 0x3f800000;
        defaultMovementParametersS_MaxRotationSpeedMult_z = 0x3f800000;
        defaultMovementParametersS_fMaxSpeed = 0x3f800000;
        defaultMovementParametersS = MovementParameters_vftable;
        defaultMovementParametersS_fAcceleration = 0x3f800000;
        defaultMovementParametersS_fDeceleration = 0x3f800000;
        defaultMovementParametersS_fAngleAcceleration = 0x3f800000;
        atexit_atonexit(atexit_NullMovementState_DoGetDefaultMovementParameters_defaultMovementParametersS);
    }
    return &defaultMovementParametersS;
}
}   // namespace ns_NullMovementState_DoGetDefaultMovementParameters

// @f4 0x1424cc0e0  bspathfinding/IMovementState.cpp:542
float NullMovementState_DoGetFlightAngleGain()
{
    return 0.0f;
}

// @f4 0x1424cc0f0  bspathfinding/IMovementState.cpp:549
class NullMovementState;

int NullMovementState_DoGetCharacterState(const NullMovementState*)
{
    return 0;
}

// @f4 0x1424cc100  bspathfinding/IMovementState.cpp:556
namespace ns_NullMovementState_DoGetUseVelocityObstacles {
class NullMovementState;

bool NullMovementState_DoGetUseVelocityObstacles(const NullMovementState*)
{
    return false;
}
}   // namespace ns_NullMovementState_DoGetUseVelocityObstacles

// @f4 0x1424cc110  bspathfinding/IMovementState.cpp:563
namespace ns_NullMovementState_DoGetCollisionFilter {
class NullMovementState;

int NullMovementState_DoGetCollisionFilter(const NullMovementState*)
{
    return 0;
}
}   // namespace ns_NullMovementState_DoGetCollisionFilter

// @f4 0x1424cc120  bspathfinding/IMovementState.cpp:571
namespace ns_NullMovementState_DoCanRotate {
class NullMovementState;

bool NullMovementState_DoCanRotate(const NullMovementState*)
{
    return false;
}
}   // namespace ns_NullMovementState_DoCanRotate

// @f4 0x1424cc130  bspathfinding/IMovementState.cpp:580
class NullMovementState;

bool NullMovementState_DoUpdatePathingRequest(const NullMovementState*)
{
    return false;
}

// @f4 0x1424cc140  bspathfinding/IMovementState.cpp:589
namespace ns_NullMovementState_DoGetFaceTargetSource {
class NiPoint3;

class NullMovementState {
public:
    virtual void DoGetFaceTargetSource(NiPoint3& location, NiPoint3& orientation) const;
};

// src: RTTI identifies the owner. The modding community documents this IMovementState slot.
void NullMovementState::DoGetFaceTargetSource(NiPoint3& location, NiPoint3& orientation) const
{
}
}   // namespace ns_NullMovementState_DoGetFaceTargetSource

// @f4 0x1424cc150  bspathfinding/IMovementState.cpp:596
namespace ns_NullMovementState_DoGetFaceTargetAllowRoll {
class NullMovementState;

bool NullMovementState_DoGetFaceTargetAllowRoll(const NullMovementState*)
{
    return false;
}
}   // namespace ns_NullMovementState_DoGetFaceTargetAllowRoll

// @f4 0x1424cc160  bspathfinding/IMovementState.cpp:605
namespace ns_NullMovementState_DoShouldDecelerateToStop {
class NullMovementState;

bool NullMovementState_DoShouldDecelerateToStop(const NullMovementState*)
{
    return true;
}
}   // namespace ns_NullMovementState_DoShouldDecelerateToStop

// @f4 0x1424cc170  bspathfinding/IMovementState.cpp:613
namespace ns_NullMovementState_DoGetMaxAngles {
class NiPoint3;

class NullMovementState {
public:
    virtual void DoGetMaxAngles(NiPoint3& maxAngles) const;
};

// src: RTTI identifies the owner. The modding community documents this IMovementState slot.
void NullMovementState::DoGetMaxAngles(NiPoint3& maxAngles) const
{
}
}   // namespace ns_NullMovementState_DoGetMaxAngles

// @f4 0x1424cc180  bspathfinding/IMovementState.cpp:620
namespace ns_NullMovementState_DoGetLookingLocation {
class NiPoint3;

class NullMovementState {
public:
    virtual void DoGetLookingLocation(NiPoint3& location) const;
};

// src: RTTI identifies the owner. The modding community documents this IMovementState slot.
void NullMovementState::DoGetLookingLocation(NiPoint3& location) const
{
}
}   // namespace ns_NullMovementState_DoGetLookingLocation

// @f4 0x1424cc190  bspathfinding/IMovementState.cpp:627
namespace ns_NullMovementState_DoGetSprinting {
class NullMovementState;

bool NullMovementState_DoGetSprinting(const NullMovementState*)
{
    return false;
}
}   // namespace ns_NullMovementState_DoGetSprinting

// @f4 0x1424cc1a0  bspathfinding/IMovementState.cpp:635
class NullMovementState;

bool NullMovementState_DoIsHovering(const NullMovementState*)
{
    return false;
}

// @f4 0x1424cc1b0  bspathfinding/IMovementState.cpp:646
namespace ns_MovementStateTransformOverride_DoGetNumericID {
struct IMovementState;

struct IMovementState {
    virtual void Unused0();
    virtual void Forward();
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 1 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 1 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetNumericID(MovementStateTransformOverride* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetNumericID

// @f4 0x1424cc1e0  bspathfinding/IMovementState.cpp:654
namespace ns_MovementStateTransformOverride_DoGetCurrentMaxSpeeds {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Forward(void* argument);
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 10 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 10 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoGetCurrentMaxSpeeds(MovementStateTransformOverride* state, void* arRetMaxSpeeds)
{
    state->GetTarget()->Forward(arRetMaxSpeeds);
}
}   // namespace ns_MovementStateTransformOverride_DoGetCurrentMaxSpeeds

// @f4 0x1424cc210  bspathfinding/IMovementState.cpp:661
namespace ns_MovementStateTransformOverride_DoGetMovementRadius {
struct IMovementState;

struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Forward();
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 11 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 11 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetMovementRadius(MovementStateTransformOverride* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetMovementRadius

// @f4 0x1424cc240  bspathfinding/IMovementState.cpp:668
namespace ns_MovementStateTransformOverride_DoGetMovementWidth {
struct IMovementState;

struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Forward();
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 12 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 12 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetMovementWidth(MovementStateTransformOverride* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetMovementWidth

// @f4 0x1424cc270  bspathfinding/IMovementState.cpp:675
namespace ns_MovementStateTransformOverride_DoGetMovementLength {
struct IMovementState;

struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Forward();
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 13 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 13 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetMovementLength(MovementStateTransformOverride* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetMovementLength

// @f4 0x1424cc2a0  bspathfinding/IMovementState.cpp:682
namespace ns_MovementStateTransformOverride_DoGetMovementHeight {
struct IMovementState;

struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Forward();
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 14 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 14 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetMovementHeight(MovementStateTransformOverride* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetMovementHeight

// @f4 0x1424cc2d0  bspathfinding/IMovementState.cpp:689
namespace ns_MovementStateTransformOverride_DoGetMovementPitch {
struct IMovementState;

struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Forward();
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 15 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 15 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetMovementPitch(MovementStateTransformOverride* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetMovementPitch

// @f4 0x1424cc300  bspathfinding/IMovementState.cpp:696
namespace ns_MovementStateTransformOverride_DoGetLookingHeight {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Forward();
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 16 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 16 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetLookingHeight(MovementStateTransformOverride* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetLookingHeight

// @f4 0x1424cc330  bspathfinding/IMovementState.cpp:703
namespace ns_MovementStateTransformOverride_DoGetPathingRadius {
struct IMovementState {
	virtual void R0();
	virtual void R1();
	virtual void R2();
	virtual void R3();
	virtual void R4();
	virtual void R5();
	virtual void R6();
	virtual void R7();
	virtual void R8();
	virtual void R9();
	virtual void R10();
	virtual void R11();
	virtual void R12();
	virtual void R13();
	virtual void R14();
	virtual void R15();
	virtual void R16();
	virtual void* Forward();
};

struct MovementStateTransformOverride {
	virtual void V0();
	virtual void DoGetNumericID();
	virtual void DoGetPathingLocation();
	virtual void DoGetLocation();
	virtual void DoGetEulerAngles();
	virtual void DoGetMovementSpeed();
	virtual void DoGetAnimationSpeed();
	virtual void DoGetCurrentSpeed();
	virtual void DoGetRotationSpeed();
	virtual void DoGetMovementRotation();
	virtual void DoGetCurrentMaxSpeeds();
	virtual void DoGetMovementRadius();
	virtual void DoGetMovementWidth();
	virtual void DoGetMovementLength();
	virtual void DoGetMovementHeight();
	virtual void DoGetMovementPitch();
	virtual void DoGetLookingHeight();
	virtual void* DoGetPathingRadius();
	virtual void DoMakeDefaultMovementParameters();
	virtual void DoGetDefaultMovementParameters();
	virtual void DoGetFlightAngleGain();
	virtual void DoGetCharacterState();
	virtual void DoGetUseVelocityObstacles();
	virtual void DoGetCollisionFilter();
	virtual void DoCanRotate();
	virtual void DoUpdatePathingRequest();
	virtual void DoGetFaceTargetSource();
	virtual void DoGetFaceTargetAllowRoll();
	virtual void DoShouldDecelerateToStop();
	virtual void DoGetMaxAngles();
	virtual void DoGetLookingLocation();
	virtual void DoGetSprinting();
	virtual void DoIsHovering();
	virtual IMovementState* GetBaseMovementState();

	void* MovementStateTransformOverride_DoGetPathingRadius();
};

void* MovementStateTransformOverride::MovementStateTransformOverride_DoGetPathingRadius()
{
	IMovementState* r = GetBaseMovementState();
	return r->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetPathingRadius

// @f4 0x1424cc360  bspathfinding/IMovementState.cpp:711
namespace ns_MovementStateTransformOverride_DoMakeDefaultMovementParameters {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Forward(void* argument);
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 18 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 18 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoMakeDefaultMovementParameters(MovementStateTransformOverride* state, void* aspParameters)
{
    state->GetTarget()->Forward(aspParameters);
}
}   // namespace ns_MovementStateTransformOverride_DoMakeDefaultMovementParameters

// @f4 0x1424cc390  bspathfinding/IMovementState.cpp:718
namespace ns_MovementStateTransformOverride_DoGetDefaultMovementParameters {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Forward();
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 19 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 19 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetDefaultMovementParameters(MovementStateTransformOverride* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetDefaultMovementParameters

// @f4 0x1424cc3c0  bspathfinding/IMovementState.cpp:725
namespace ns_MovementStateTransformOverride_DoGetFlightAngleGain {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Forward();
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 20 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 20 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetFlightAngleGain(MovementStateTransformOverride* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetFlightAngleGain

// @f4 0x1424cc3f0  bspathfinding/IMovementState.cpp:731
namespace ns_MovementStateTransformOverride_DoGetCharacterState {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Forward();
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 21 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 21 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetCharacterState(MovementStateTransformOverride* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetCharacterState

// @f4 0x1424cc420  bspathfinding/IMovementState.cpp:737
namespace ns_MovementStateTransformOverride_DoGetUseVelocityObstacles {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Forward();
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 22 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 22 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetUseVelocityObstacles(MovementStateTransformOverride* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetUseVelocityObstacles

// @f4 0x1424cc450  bspathfinding/IMovementState.cpp:743
struct Position {
    float x;
    float y;
    float z;
};

struct Location;
struct SpatialObject;

struct LocationProvider {
    virtual void Destroy();
    virtual void Reset();
    virtual void Describe(Location* location);
};

struct SpatialDispatch {
    void* objectMethods[3];
    void (*readPosition)(SpatialObject*, Position*);
    void* geometryMethods[29];
    LocationProvider* (*getLocationProvider)(SpatialObject*);
};

struct SpatialObject {
    const SpatialDispatch* dispatch;
};

void BSPathingLocation_SetLocation(Location*, const Position*);

void MovementStateTransformOverride_DoGetPathingLocation(SpatialObject* object, Location* location)
{
    LocationProvider* provider = object->dispatch->getLocationProvider(object);
    provider->Describe(location);
    Position position;
    object->dispatch->readPosition(object, &position);
    BSPathingLocation_SetLocation(location, &position);
}

// @f4 0x1424cc4b0  bspathfinding/IMovementState.cpp:755
namespace ns_MovementStateTransformOverride_DoGetCollisionFilter {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Forward();
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 23 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 23 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetCollisionFilter(MovementStateTransformOverride* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetCollisionFilter

// @f4 0x1424cc4e0  bspathfinding/IMovementState.cpp:762
namespace ns_MovementStateTransformOverride_DoCanRotate {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Forward();
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 24 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 24 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoCanRotate(MovementStateTransformOverride* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoCanRotate

// @f4 0x1424cc510  bspathfinding/IMovementState.cpp:770
namespace ns_MovementStateTransformOverride_DoUpdatePathingRequest {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Forward(void* argument);
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 25 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 25 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoUpdatePathingRequest(MovementStateTransformOverride* state, void* arspRequest)
{
    state->GetTarget()->Forward(arspRequest);
}
}   // namespace ns_MovementStateTransformOverride_DoUpdatePathingRequest

// @f4 0x1424cc540  bspathfinding/IMovementState.cpp:778
namespace ns_MovementStateTransformOverride_DoGetFaceTargetSource {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Forward(void* first, void* second);
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 26 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its two arguments to virtual function 26 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoGetFaceTargetSource(MovementStateTransformOverride* state, void* arLocation, void* arOrientation)
{
    state->GetTarget()->Forward(arLocation, arOrientation);
}
}   // namespace ns_MovementStateTransformOverride_DoGetFaceTargetSource

// @f4 0x1424cc580  bspathfinding/IMovementState.cpp:785
namespace ns_MovementStateTransformOverride_DoGetFaceTargetAllowRoll {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Forward();
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 27 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 27 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetFaceTargetAllowRoll(MovementStateTransformOverride* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetFaceTargetAllowRoll

// @f4 0x1424cc5b0  bspathfinding/IMovementState.cpp:793
namespace ns_MovementStateTransformOverride_DoShouldDecelerateToStop {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Forward(float value, void* argument);
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 28 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call with its float and pointer arguments to virtual function 28 of
// the object the state's virtual function 33 returns.
void MovementStateTransformOverride_DoShouldDecelerateToStop(MovementStateTransformOverride* state, float afCurrentSpeedC, void* arfNonDecelerateStopDistance)
{
    state->GetTarget()->Forward(afCurrentSpeedC, arfNonDecelerateStopDistance);
}
}   // namespace ns_MovementStateTransformOverride_DoShouldDecelerateToStop

// @f4 0x1424cc5f0  bspathfinding/IMovementState.cpp:800
namespace ns_MovementStateTransformOverride_DoGetMaxAngles {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Forward(void* argument);
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 29 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 29 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoGetMaxAngles(MovementStateTransformOverride* state, void* arMaxAngles)
{
    state->GetTarget()->Forward(arMaxAngles);
}
}   // namespace ns_MovementStateTransformOverride_DoGetMaxAngles

// @f4 0x1424cc620  bspathfinding/IMovementState.cpp:806
namespace ns_MovementStateTransformOverride_DoGetLookingLocation {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Forward(void* argument);
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 30 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 30 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoGetLookingLocation(MovementStateTransformOverride* state, void* arLocation)
{
    state->GetTarget()->Forward(arLocation);
}
}   // namespace ns_MovementStateTransformOverride_DoGetLookingLocation

// @f4 0x1424cc650  bspathfinding/IMovementState.cpp:813
namespace ns_MovementStateTransformOverride_DoGetSprinting {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Forward();
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 31 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 31 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetSprinting(MovementStateTransformOverride* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetSprinting

// @f4 0x1424cc680  bspathfinding/IMovementState.cpp:820
namespace ns_MovementStateTransformOverride_DoIsHovering {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Forward();
};

struct MovementStateTransformOverride {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual IMovementState* GetTarget();
};

// src: RTTI (slot 32 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 32 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoIsHovering(MovementStateTransformOverride* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoIsHovering

// @f4 0x142b391c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_IMovementState {
extern float DEG_1_IMovementState;
extern float real_41700000;
extern float DEG_15_IMovementState;

void init_DEG_15_IMovementState()
{
	DEG_15_IMovementState = real_41700000 * DEG_1_IMovementState;
}
}   // namespace ns_init_DEG_15_IMovementState

// @f4 0x142b391e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_IMovementState {
extern float DEG_TO_RAD_IMovementState;
extern float DEG_1_IMovementState;

void init_DEG_1_IMovementState()
{
    DEG_1_IMovementState = DEG_TO_RAD_IMovementState;
}
}   // namespace ns_init_DEG_1_IMovementState

// @f4 0x142b39200  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_IMovementState {
extern float DEG_15_IMovementState;
extern float fMaxAngleToConsiderForwardC_IMovementState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_IMovementState()
{
    fMaxAngleToConsiderForwardC_IMovementState = DEG_15_IMovementState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_IMovementState

// @f4 0x142b39220  bspathfinding/MovementDefines.h:205
extern float DEG_1_IMovementState;
extern float fSmallAngleS_IMovementState;

void init_Movement_Constants_fSmallAngleS_IMovementState()
{
    fSmallAngleS_IMovementState = DEG_1_IMovementState;
}

// @f4 0x142b39240  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_IMovementState {
extern float DEG_1_IMovementState;
extern float fSmallAngleSpeedS_IMovementState;

void init_Movement_Constants_fSmallAngleSpeedS_IMovementState()
{
    fSmallAngleSpeedS_IMovementState = DEG_1_IMovementState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_IMovementState

// @f4 0x142c021c0
namespace ns_atexit_NullMovementState_DoGetDefaultMovementParameters_defaultMovementParametersS {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IMovementParameters_vftable[];
extern unsigned char defaultMovementParametersS_uiRefCount[];
extern void* defaultMovementParametersS;
void BSIntrusiveRefCounted_dtor(void*);

void atexit_NullMovementState_DoGetDefaultMovementParameters_defaultMovementParametersS()
{
    defaultMovementParametersS = IMovementParameters_vftable;
    BSIntrusiveRefCounted_dtor(defaultMovementParametersS_uiRefCount);
}
}   // namespace ns_atexit_NullMovementState_DoGetDefaultMovementParameters_defaultMovementParametersS
