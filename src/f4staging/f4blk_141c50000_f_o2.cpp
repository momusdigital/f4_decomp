// src/f4staging/f4blk_141c50000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141c5f010
namespace f4m_141c5f010 {
// NiPSysGravityModifier::LoadBinary (vtable slot 27): loads the base
// modifier data, the gravity object link, axis, decay, strength, force type,
// turbulence (10.0.1.14 and up) and the world-aligned flag.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void FUN_141bb9fe0(NiStream* stream);
void FUN_141b8f960(NiPoint3* point, NiStream* stream);
struct NiPSysGravityModifier
{
	char pad00[0x38];
	NiPoint3 gravityAxis;   // +0x38
	float decay;            // +0x44
	float strength;         // +0x48
	uint32_t forceType;     // +0x4C
	float turbulence;       // +0x50
	float turbulenceScale;  // +0x54
	bool worldAligned;      // +0x58
};

void FUN_141c64e40(NiPSysGravityModifier* self, NiStream* stream);

void FUN_141c5f010(NiPSysGravityModifier* self, NiStream* stream)
{
	FUN_141c64e40(self, stream);
	FUN_141bb9fe0(stream);
	FUN_141b8f960(&self->gravityAxis, stream);
	StreamRead(stream, &self->decay, 4);
	StreamRead(stream, &self->strength, 4);
	StreamRead(stream, &self->forceType, 4);
	if (stream->fileVersion >= 0x0A00010E) {
		StreamRead(stream, &self->turbulence, 4);
		StreamRead(stream, &self->turbulenceScale, 4);
	}
	StreamRead(stream, &self->worldAligned, 1);
}
}   // namespace f4m_141c5f010

// @f4 0x141c5f120
namespace f4m_141c5f120 {
// Links a particle gravity modifier after loading: its base class's links, then its gravity object.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    NiObject* FUN_141bba1a0();   // the next linked object of the stream being loaded

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiPSysModifier)
class NiPSysModifier : public NiObject
{
public:
    void FUN_141c64ee0(NiStream& stream);   // NiPSysModifier::LinkObject, the base class's own
};

// src: RTTI (NiPSysGravityModifier); the field as the NIF format names it (NifTools nif.xml).
class NiPSysGravityModifier : public NiPSysModifier
{
public:
    void FUN_141c5f120(NiStream& stream);

    unsigned char unknown010[0x20];
    NiAVObject* gravityObject;
};

void NiPSysGravityModifier::FUN_141c5f120(NiStream& stream)
{
    NiPSysModifier::FUN_141c64ee0(stream);
    gravityObject = static_cast<NiAVObject*>(stream.FUN_141bba1a0());
}
}   // namespace f4m_141c5f120

// @f4 0x141c5f160
namespace f4m_141c5f160 {
void FUN_141c64f10();

void FUN_141c5f160(void)
{
    FUN_141c64f10();
    return;
}
}   // namespace f4m_141c5f160

// @f4 0x141c5f170
namespace f4m_141c5f170 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback6)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback7)(uint64_t, uint64_t, uint64_t);
void FUN_141c64f60();
void FUN_141b8f9f0(uint64_t, uint64_t);

void FUN_141c5f170(int64_t argument1,int64_t *argument2)



{

  int64_t *value1;

  int64_t value2;

  

  FUN_141c64f60();

  (*reinterpret_cast<const StoredCallback1*>((*argument2 + 0x58)))((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x30)));

  FUN_141b8f9f0((uint64_t)(argument1 + 0x38),(uint64_t)(argument2));

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x44), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x48), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback4*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x4c), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x50), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback6*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x54), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = (int64_t *)argument2[0x74];

  value2 = (*reinterpret_cast<const StoredCallback7*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument1 + 0x58), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  return;

}
}   // namespace f4m_141c5f170

// @f4 0x141c5f3e0
namespace f4m_141c5f3e0 {
struct FixedString {
    const char* text;
};
struct SceneObject;
struct Point3 {
    float x;
    float y;
    float z;

    Point3(const Point3& point) : x(point.x), y(point.y), z(point.z) {}
};
enum GravityForceType {
    PlanarForce,
    SphericalForce
};
class NiPSysGravityModifier;
FixedString* FUN_141b41d40(FixedString*, const char*);
void FUN_141b41e60(FixedString*);
void FUN_141c651d0(NiPSysGravityModifier*, const FixedString*, uint32_t);

class NiPSysGravityModifier {
public:
    virtual ~NiPSysGravityModifier();

    NiPSysGravityModifier(SceneObject* object, const Point3& axis, float decay,
                          float strength, GravityForceType force, float turbulence, float scale)
        : gravityObject(object), gravityAxis(axis), decay(decay), strength(strength),
          force(force), turbulence(turbulence), scale(scale), worldAligned(false)
    {
    }

    NiPSysGravityModifier* FUN_141c5f3e0(const char* name, SceneObject* object,
                                       const Point3& axis, float decay, float strength,
                                       GravityForceType force, float turbulence, float scale);

private:
    FixedString name;
    uint32_t order;
    void* particleSystem;
    bool active;
    void* modifierState;
    SceneObject* gravityObject;
    Point3 gravityAxis;
    float decay;
    float strength;
    GravityForceType force;
    float turbulence;
    float scale;
    bool worldAligned;
};

NiPSysGravityModifier* NiPSysGravityModifier::FUN_141c5f3e0(
    const char* name, SceneObject* object, const Point3& axis, float decay,
    float strength, GravityForceType force, float turbulence, float scale)
{
    FixedString modifierName;
    FUN_141c651d0(this, FUN_141b41d40(&modifierName, name), 4000);
    FUN_141b41e60(&modifierName);
    this->NiPSysGravityModifier::NiPSysGravityModifier(object, axis, decay, strength, force,
                                                      turbulence, scale);
    return this;
}
}   // namespace f4m_141c5f3e0
