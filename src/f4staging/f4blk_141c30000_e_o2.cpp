// src/f4staging/f4blk_141c30000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x141c3e0b0
namespace f4m_141c3e0b0 {
// src: PC_PDB_2019 0x141c3e0b0
// NiLookAtInterpolator::CopyMembers(NiLookAtInterpolator* pkDest, NiCloningProcess& kCloning)

class String {
public:
    const char* value;
    void FUN_141b41d40(const char* text);
    void FUN_141b41ed0(const String& other);
};
extern "C" String DAT_1458d4170;
extern "C" unsigned int DAT_1458d4178;
extern "C" const char DAT_142c4bb83[];
extern "C" void DAT_142b57d10();
extern "C" int atexit(void (*)());

struct Ref {
    virtual void v0();
    virtual void DeleteThis();
    long count;
    Ref* FUN_141b94b00();
};
struct Ptr {
    Ref* value;
    Ptr& operator=(Ref* p) {
        Ref* old = value;
        if (old != p) {
            if (p) _InterlockedIncrement(&p->count);
            value = p;
            if (old) {
                uint32_t newRefCount = _InterlockedDecrement(&old->count);
                if (newRefCount == 0) old->DeleteThis();
            }
        }
        return *this;
    }
};

union Flags {
    unsigned short w;
    struct {
        unsigned short bit0 : 1;
        unsigned short mid : 2;
        unsigned short rest : 13;
    } f;
    void SetBit(bool b, unsigned short m) { if (b) w |= m; else w &= ~m; }
};
struct Transform {
    unsigned field00, field04, field08, field0c, field10, field14, field18, field1c;
};
class NiCloningProcess {};
class NiLookAtInterpolator {
public:
    void* field00;
    void* field08;
    void* field10;
    Flags flags;
    unsigned short field1a;
    unsigned field1c;
    void* field20;
    String name;
    Transform transform;
    Ptr refs[3];
    void FUN_141c2bcc0(NiLookAtInterpolator* dest, NiCloningProcess& clone);
    void CopyMembers(NiLookAtInterpolator* dest, NiCloningProcess& clone); // src: PC_PDB_2019 0x141c3e0b0
};

void NiLookAtInterpolator::CopyMembers(NiLookAtInterpolator* dest, NiCloningProcess& clone)
{
    FUN_141c2bcc0(dest, clone);
    dest->flags.w = flags.w;
    dest->flags.SetBit((flags.w & 1) != 0, 1);
    dest->flags.f.mid = flags.f.mid;
    dest->field20 = field20;
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        DAT_1458d4170.FUN_141b41d40(DAT_142c4bb83);
        atexit(&DAT_142b57d10);
    }
    dest->name.FUN_141b41ed0(DAT_1458d4170);
    dest->transform = transform;
    for (int i = 0; i < 3; ++i)
        if (refs[i].value)
            dest->refs[i] = refs[i].value->FUN_141b94b00();
}
}   // namespace f4m_141c3e0b0

// @f4 0x141c3e1e0
namespace f4m_141c3e1e0 {
extern "C" void FUN_141c2bcd0(void* self);
extern "C" void* FUN_141bba130(void* self);
extern "C" void FUN_141bb9a50(void* self, void* out);
extern "C" void FUN_141c1c000(void* self, void* src);

struct Cls_141c3e1e0 {
    uint8_t unk00[0x18];
    uint8_t unk18[0x08];
    void* unk20;
    uint8_t unk28[0x08];
    uint8_t unk30[0x20];
};

struct RefCounted_141c3e1e0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Src_141c3e1e0 {
    uint8_t unk00[0x398];
    void* unk398;
};

extern "C" void FUN_141c3e1e0(Cls_141c3e1e0* self, Src_141c3e1e0* src)
{
    FUN_141c2bcd0(self);
    void* rbx = src->unk398;
    void** vtbl = *reinterpret_cast<void***>(rbx);
    void* rax = reinterpret_cast<void*(*)(void*, void*, uint32_t)>(vtbl[5])(rbx, &self->unk18, 2);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) =
        reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8)) + reinterpret_cast<uintptr_t>(rax));
    void* r = FUN_141bba130(src);
    self->unk20 = r;
    FUN_141bb9a50(src, &self->unk28);
    FUN_141c1c000(&self->unk30, src);

    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x50;
    uint64_t count = 3;
    do {
        void* rax2 = FUN_141bba130(src);
        void* rcx = *reinterpret_cast<void**>(p);
        if (rcx != rax2) {
            if (rax2 != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted_141c3e1e0*>(rax2)->refCount);
            }
            *reinterpret_cast<void**>(p) = rax2;
            if (rcx != nullptr) {
                long count50 = _InterlockedDecrement(&reinterpret_cast<RefCounted_141c3e1e0*>(rcx)->refCount);
                if (count50 == 0) {
                    void** vtbl2 = *reinterpret_cast<void***>(rcx);
                    reinterpret_cast<void(*)(void*)>(vtbl2[1])(rcx);
                }
            }
        }
        p += 8;
        --count;
    } while (count != 0);
}
}   // namespace f4m_141c3e1e0

// @f4 0x141c3e2a0
namespace f4m_141c3e2a0 {
void FUN_141c2bce0();

void FUN_141c3e2a0(void)
{
    FUN_141c2bce0();
    return;
}
}   // namespace f4m_141c3e2a0

// @f4 0x141c3e2b0
namespace f4m_141c3e2b0 {
// Registers the look-at interpolator with the stream: its base class's objects, its three interpolators (stops
// with false when one fails), then the name of its look-at target.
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

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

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

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
public:
    bool FUN_141c2bcf0(NiStream& stream);   // NiInterpolator::RegisterStreamables, the base class's own
};

// src: RTTI (NiLookAtInterpolator); a private stand-in until include/ has the type.
class NiLookAtInterpolator : public NiInterpolator
{
public:
    bool FUN_141c3e2b0(NiStream& stream);

    unsigned char unknown010[0x18];
    BSFixedString lookAtName;
    unsigned char unknown030[0x20];
    NiInterpolator* interpolators[3];
};

bool NiLookAtInterpolator::FUN_141c3e2b0(NiStream& stream)
{
    if (!NiInterpolator::FUN_141c2bcf0(stream))
        return false;
    for (uint32_t i = 0; i < 3; ++i)
    {
        NiInterpolator* interpolator = interpolators[i];
        if (interpolator && !interpolator->RegisterStreamables(stream))
            return false;
    }
    stream.RegisterFixedString(lookAtName);
    return true;
}
}   // namespace f4m_141c3e2b0

// @f4 0x141c3e340
namespace f4m_141c3e340 {
// Reference: saved FNV nilookatinterpolator.cpp SaveToStream; binary stream and virtual link ABI independently checked, local helper family task0849.
struct BinaryStream {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual unsigned __int64 Write(const void*,unsigned __int64);unsigned __int64 position;void BinaryWrite(const void* p,unsigned __int64 bytes){position+=Write(p,bytes);}};
struct Stream {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void RegisterObject(void*);
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
void* field198;
void* field1a0;
void* field1a8;
void* field1b0;
void* field1b8;
void* field1c0;
void* field1c8;
void* field1d0;
void* field1d8;
void* field1e0;
void* field1e8;
void* field1f0;
void* field1f8;
void* field200;
void* field208;
void* field210;
void* field218;
void* field220;
void* field228;
void* field230;
void* field238;
void* field240;
void* field248;
void* field250;
void* field258;
void* field260;
void* field268;
void* field270;
void* field278;
void* field280;
void* field288;
void* field290;
void* field298;
void* field2a0;
void* field2a8;
void* field2b0;
void* field2b8;
void* field2c0;
void* field2c8;
void* field2d0;
void* field2d8;
void* field2e0;
void* field2e8;
void* field2f0;
void* field2f8;
void* field300;
void* field308;
void* field310;
void* field318;
void* field320;
void* field328;
void* field330;
void* field338;
void* field340;
void* field348;
void* field350;
void* field358;
void* field360;
void* field368;
void* field370;
void* field378;
void* field380;
void* field388;
void* field390;
void* field398;
BinaryStream* underlying;void FUN_141bb9af0(const void*);};
struct Name {void* data;};struct Transform {void* field0;void* field8;void* field10;void* field18;void FUN_141c1c050(Stream*);};
struct Object {void* field0;void* field8;void* field10;unsigned short flags,field1a;unsigned field1c;void* target;Name name;Transform transform;void* children[3];void FUN_141c2bd00(Stream*);void FUN_141c3e340(Stream*);};
void Object::FUN_141c3e340(Stream* stream){FUN_141c2bd00(stream);stream->underlying->BinaryWrite(&flags,sizeof(flags));stream->RegisterObject(target);stream->FUN_141bb9af0(&name);transform.FUN_141c1c050(stream);for(unsigned i=0;i<3;++i)stream->RegisterObject(children[i]);}
}   // namespace f4m_141c3e340

// @f4 0x141c3e3e0
namespace f4m_141c3e3e0 {
// src: PC_PDB_2019 0x141c3e3e0
// NiLookAtInterpolator equality: the interpolator base state, the look-at flags,
// the looked-at object, the transform value and the three child interpolator
// slots all have to agree.


// Base class of every game object: a vtable pointer and the reference count.
// The engine's object base declares thirty virtual functions ahead of IsEqual,
// so IsEqual sits in slot 31 (vtable offset 0xf8).
class NiObject
{
public:
    virtual ~NiObject();
    virtual void vBase01(); virtual void vBase02(); virtual void vBase03(); virtual void vBase04(); virtual void vBase05();
    virtual void vBase06(); virtual void vBase07(); virtual void vBase08(); virtual void vBase09(); virtual void vBase10();
    virtual void vBase11(); virtual void vBase12(); virtual void vBase13(); virtual void vBase14(); virtual void vBase15();
    virtual void vBase16(); virtual void vBase17(); virtual void vBase18(); virtual void vBase19(); virtual void vBase20();
    virtual void vBase21(); virtual void vBase22(); virtual void vBase23(); virtual void vBase24(); virtual void vBase25();
    virtual void vBase26(); virtual void vBase27(); virtual void vBase28(); virtual void vBase29(); virtual void vBase30();
    virtual bool IsEqual(NiObject* pkObject);

    uint32_t m_uiRefCount;      // 0x08
    uint32_t m_uiUnknown;       // 0x0c
};

// Base class of the interpolators: a plain NiObject with animation state.
class NiInterpolator : public NiObject
{
public:
    bool FUN_141c2bd10(NiObject* pkObject);

    char m_kBase[0x18 - 0x10 - 4];  // 0x10: interpolator state
};

// A quaternion transform: rotation, translation and scale in one value.
class NiQuatTransform
{
public:
    bool operator!=(const NiQuatTransform& kRhs) const;

    float m_afValues[8];        // 0x00
};

// An interpolator that keeps an object pointed at another one.
class NiLookAtInterpolator : public NiInterpolator
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    uint16_t m_uFlags;                            // 0x18: look-at flags
    NiObject* m_pkLookAt;                         // 0x20: the looked-at object
    void* m_kLookAtName;                          // 0x28: name of the looked-at node
    NiQuatTransform m_kTransformValue;            // 0x30: current transform
    NiObject* m_aspInterpolators[3];               // 0x50: the child interpolators
};

bool NiLookAtInterpolator::IsEqual(NiObject* pkObject)
{
    if (!FUN_141c2bd10(pkObject))
        return false;

    NiLookAtInterpolator* pkDest = (NiLookAtInterpolator*)pkObject;

    if (m_uFlags != pkDest->m_uFlags)
        return false;

    if ((m_pkLookAt && !pkDest->m_pkLookAt) || (!m_pkLookAt && pkDest->m_pkLookAt))
        return false;

    if (m_pkLookAt && pkDest->m_pkLookAt && !m_pkLookAt->IsEqual(pkDest->m_pkLookAt))
        return false;

    if (m_kTransformValue != pkDest->m_kTransformValue)
        return false;

    for (uint32_t i = 0; i < 3; ++i)
    {
        NiObject* pkA = m_aspInterpolators[i];
        NiObject* pkB = pkDest->m_aspInterpolators[i];

        // One of the two slots holds an object, or both hold different ones.
        if ((pkA && (!pkB || !pkA->IsEqual(pkB))) || (!pkA && pkB))
            return false;
    }

    return true;
}
}   // namespace f4m_141c3e3e0
