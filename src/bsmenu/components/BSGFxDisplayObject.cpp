// Functions of bsmenu/components/BSGFxDisplayObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include <memory>
#include <windows.h>
#include <intrin.h>
#include "types/BSGFxFunctionBase.h"

// @f4 0x14210cf40  bsmenu/components/BSGFxDisplayObject.cpp:34
namespace ns_BSGFxDisplayObject_DisplayObjectInit_ctor {
class BSFixedStringCS { public: BSFixedStringCS(); const char* data; };

struct Matrix3x4F
{
	union { float M[3][4]; uint64_t Q[6]; };
	Matrix3x4F() { memset(M[0], 0, 16); memset(M[1], 0, 16); memset(M[2], 0, 16); M[0][0] = 1.0f; M[1][1] = 1.0f; M[2][2] = 1.0f; }
};
struct Matrix4F
{
	union { float M[4][4]; uint64_t Q[8]; };
	Matrix4F() { memset(M[0], 0, 16); memset(M[1], 0, 16); memset(M[2], 0, 16); memset(M[3], 0, 16); M[0][0] = 1.0f; M[1][1] = 1.0f; M[2][2] = 1.0f; M[3][3] = 1.0f; }
};

class BSGFxDisplayObject
{
public:
	struct DisplayObjectInit
	{
		DisplayObjectInit();
		uint8_t unk00[0x60];
		Matrix3x4F matrix3D;    // 60
		Matrix4F projection;    // 90
		uint32_t unkD0;
		uint16_t flags;         // D4
		uint8_t unkD6[0xe0 - 0xd6];
		BSFixedStringCS name;   // E0
		BSFixedStringCS path;   // E8
		int32_t index;          // F0
		uint64_t unkF8;
		uint64_t unk100;
		struct Ptr { Ptr() : p(0) {} void* p; } unk108;
	};
};

// src: PC_PDB_2019 0x14210cf40
BSGFxDisplayObject::DisplayObjectInit::DisplayObjectInit() : flags(0), index(-1), unkF8(0), unk100(0)
{
}
}   // namespace ns_BSGFxDisplayObject_DisplayObjectInit_ctor

// @f4 0x14210d040  bsmenu/components/BSGFxDisplayObject.cpp:43
namespace ns_BSGFxDisplayObject_DisplayObjectInit_ctor_char {
namespace Scaleform
{
namespace Render
{
template <class T>
struct __declspec(align(16)) Matrix3x4
{
    T m[3][4];
};

template <class T>
struct __declspec(align(16)) Matrix4x4
{
    T m[4][4];
};

enum EdgeAAMode
{
    EdgeAA_Default = 0
};
}

struct ArrayDefaultPolicy
{
};

template <class T, int Size, class Policy>
struct ArrayCPP
{
    void* Data;
    unsigned __int64 Count;
    unsigned __int64 Capacity;

    ArrayCPP() : Data(nullptr), Count(0), Capacity(0)
    {
    }
};

namespace GFx
{
struct MemberValue;

class MemberValueSet : public Scaleform::ArrayCPP<MemberValue, 2, Scaleform::ArrayDefaultPolicy>
{
};

class Value
{
public:
    struct DisplayInfo
    {
        double X;
        double Y;
        double Rotation;
        double XScale;
        double YScale;
        double Alpha;
        double Z;
        double XRotation;
        double YRotation;
        double ZScale;
        double FOV;
        Scaleform::Render::Matrix3x4<float> ViewMatrix3D;
        Scaleform::Render::Matrix4x4<float> ProjectionMatrix3D;
        Scaleform::Render::EdgeAAMode EdgeAAMode;
        unsigned short VarsSet;
        bool Visible;

        void SetVarSet(unsigned short aFlags)
        {
            VarsSet |= aFlags;
        }

        DisplayInfo()
        {
            memset(&ViewMatrix3D, 0, sizeof(ViewMatrix3D));
            ViewMatrix3D.m[0][0] = 1.0f;
            ViewMatrix3D.m[1][1] = 1.0f;
            ViewMatrix3D.m[2][2] = 1.0f;
            memset(&ProjectionMatrix3D, 0, sizeof(ProjectionMatrix3D));
            ProjectionMatrix3D.m[0][0] = 1.0f;
            ProjectionMatrix3D.m[1][1] = 1.0f;
            ProjectionMatrix3D.m[2][2] = 1.0f;
            ProjectionMatrix3D.m[3][3] = 1.0f;
            VarsSet = 0;
        }
    };
};
}
}

struct BSStringPool
{
    struct Entry;
};

class BSFixedStringCS
{
public:
    BSFixedStringCS();
    BSFixedStringCS(const char* apString);

private:
    BSStringPool::Entry* pData;
};

class BSGFxDisplayObject
{
public:
    class DisplayObjectInit
    {
    public:
        Scaleform::GFx::Value::DisplayInfo initDisplayInfo;
        BSFixedStringCS symbolName;
        BSFixedStringCS instanceName;
        int depth;
        Scaleform::GFx::MemberValueSet initArgs;

        DisplayObjectInit(const char* apSymbolName);
    };
};

// src: PC_PDB_2019 0x14210d040
BSGFxDisplayObject::DisplayObjectInit::DisplayObjectInit(const char* apSymbolName)
    : symbolName(apSymbolName), depth(-1)
{
    initDisplayInfo.SetVarSet(0x60);
    initDisplayInfo.Alpha = 100.0;
    bool* pVisible = &initDisplayInfo.Visible;
    *pVisible = false;
    initDisplayInfo.SetVarSet(0x05);
    initDisplayInfo.Rotation = 0.0;
    initDisplayInfo.X = 0.0;
    initDisplayInfo.SetVarSet(0x02);
    initDisplayInfo.Y = 0.0;
}
}   // namespace ns_BSGFxDisplayObject_DisplayObjectInit_ctor_char

// @f4 0x14210d180  bsmenu/components/BSGFxDisplayObject.cpp:59
namespace ns_BSGFxDisplayObject_ctor {
struct Member8
{
	char data[0x38];
};

struct BSGFxDisplayObject
{
	void** pVtable;
	Member8 k8;
	unsigned __int64 u40;
	unsigned __int64 u48;
};
void BSGFxObject_ctor(void* apThis);
extern void* BSGFxDisplayObject_vftable[];

BSGFxDisplayObject* BSGFxDisplayObject_ctor(BSGFxDisplayObject* apThis)
{
	BSGFxObject_ctor(&apThis->k8);
	apThis->pVtable = BSGFxDisplayObject_vftable;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace ns_BSGFxDisplayObject_ctor

// @f4 0x14210d1c0  bsmenu/components/BSGFxDisplayObject.cpp:71
// BSGFxDisplayObject constructor: installs its vtable and caches the "height" and
// "width" properties of the embedded object.  src: RTTI (??_7BSGFxDisplayObject@@6B@)
// and the property-name strings in the executable.
extern char BSGFxDisplayObject_vftable;

extern "C" void BSGFxObject_ctor_Scaleform_Value(void* object);
extern "C" float BSGFxObject_GetMemberFloat(void* object, const char* property);

struct BSGFxDisplayObject {
    void* vtable;      // +0x00
    char object[0x38]; // +0x08
    BSGFxDisplayObject* pParentDisplayObject;       // +0x40
    float width;       // +0x48
    float height;      // +0x4c

    BSGFxDisplayObject();
};

BSGFxDisplayObject::BSGFxDisplayObject()
{
    BSGFxObject_ctor_Scaleform_Value(this->object);
    this->vtable = &BSGFxDisplayObject_vftable;
    this->pParentDisplayObject = nullptr;
    float height = BSGFxObject_GetMemberFloat(this->object, "height");
    float width = BSGFxObject_GetMemberFloat(this->object, "width");
    this->height = height;
    this->width = width;
}

// @f4 0x14210d240  bsmenu/components/BSGFxDisplayObject.cpp:79
namespace ns_BSGFxDisplayObject_ctor_Value_char {
extern "C" void BSGFxObject_ctor_Value_char(void* self);
extern "C" float BSGFxObject_GetMemberFloat(void* self, const char* name);
extern "C" void* BSGFxDisplayObject_vftable;

struct BSGFxDisplayObject {
    void* vtable;
    uint64_t unk08[7];
    uint64_t pParentDisplayObject;
    float width;
    float height;
};

extern "C" BSGFxDisplayObject* BSGFxDisplayObject_ctor_Value_char(BSGFxDisplayObject* self)
{
    BSGFxObject_ctor_Value_char(&self->unk08[0]);
    self->vtable = &BSGFxDisplayObject_vftable;
    self->pParentDisplayObject = 0;
    float height = BSGFxObject_GetMemberFloat(&self->unk08[0], "height");
    float width = BSGFxObject_GetMemberFloat(&self->unk08[0], "width");
    self->height = height;
    self->width = width;
    return self;
}
}   // namespace ns_BSGFxDisplayObject_ctor_Value_char

// @f4 0x14210d2c0  bsmenu/components/BSGFxDisplayObject.cpp:93
namespace ns_BSGFxDisplayObject_ctor_Movie {
extern "C" void BSGFxObject_ctor_Movie_char(void* self);
extern "C" float BSGFxObject_GetMemberFloat(void* self, const char* name);
extern "C" void* BSGFxDisplayObject_vftable;

struct BSGFxDisplayObject {
    void* vtable;
    uint64_t unk08[7];
    uint64_t pParentDisplayObject;
    float width;
    float height;
};

extern "C" BSGFxDisplayObject* BSGFxDisplayObject_ctor_Movie(BSGFxDisplayObject* self)
{
    BSGFxObject_ctor_Movie_char(&self->unk08[0]);
    self->vtable = &BSGFxDisplayObject_vftable;
    self->pParentDisplayObject = 0;
    float height = BSGFxObject_GetMemberFloat(&self->unk08[0], "height");
    float width = BSGFxObject_GetMemberFloat(&self->unk08[0], "width");
    self->height = height;
    self->width = width;
    return self;
}
}   // namespace ns_BSGFxDisplayObject_ctor_Movie

// @f4 0x14210d340  bsmenu/components/BSGFxDisplayObject.cpp:107
namespace ns_BSGFxDisplayObject_ctor_DisplayObjectInit {
extern const void* const BSGFxDisplayObject_vftable[];
extern const char str_height[];
extern const char str_width[];

struct BSGFxDisplayObject
{
    const void* const* vtable;
    uint64_t pObjectInterface;
    uint64_t unk10;
    uint64_t mValue;
    uint64_t DataAux;
    uint64_t pFunctionsA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    void* pParentDisplayObject;
    float width;
    float height;
};

struct ValueHolder
{
    void* map_;
    uint32_t flags;
    uint32_t unk0c;
    void* unk10;
};

void* BSGFxDisplayObject_CreateChildDisplayObject(void* out, void* source);
void BSGFxObject_ctor_Scaleform_Value(void* target, void* value);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* a, void* b, void* c);
float BSGFxObject_GetMemberFloat(void* target, const char* name);

BSGFxDisplayObject* BSGFxDisplayObject_ctor_DisplayObjectInit(BSGFxDisplayObject* object, void* arParentObject)
{
    ValueHolder holder;
    void* src = arParentObject;
    if (src != 0)
        src = (char*)src + 8;

    void* value = BSGFxDisplayObject_CreateChildDisplayObject(&holder, src);
    BSGFxObject_ctor_Scaleform_Value(&object->pObjectInterface, value);

    uint32_t flags = holder.flags;
    if ((uint8_t)((flags >> 6) & 1))
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(holder.map_, &holder, holder.unk10);

    object->vtable = BSGFxDisplayObject_vftable;
    object->pParentDisplayObject = arParentObject;

    float height = BSGFxObject_GetMemberFloat(&object->pObjectInterface, str_height);
    float width = BSGFxObject_GetMemberFloat(&object->pObjectInterface, str_width);

    object->height = height;
    object->width = width;
    return object;
}
}   // namespace ns_BSGFxDisplayObject_ctor_DisplayObjectInit

// @f4 0x14210d4d0  bsmenu/components/BSGFxDisplayObject.cpp:155
// src: PC_PDB_2019 0x14210d4d0 (declaration types; members are read and written at byte offsets)

bool Scaleform_GFx_Value_ObjectInterface_AttachMovie(uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, int32_t, uint8_t*);
bool Scaleform_GFx_Value_ObjectInterface_SetDisplayInfo(uint8_t*, uint8_t*, uint8_t*);
uint8_t* BSFixedStringCS_QString(uint8_t*);

uint8_t* BSGFxDisplayObject_CreateChildDisplayObject(uint8_t* a0, uint8_t* a1, uint8_t* a2)
{
    uint16_t v0;
    uint8_t* string;
    uint8_t* string2;
    uint16_t t2;
    uint64_t t3;
    uint64_t t4;
    bool setDisplayInfo;
    *(uint64_t*)(a0) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x8) = 0;
    string = BSFixedStringCS_QString((a2 + 0xe8));
    string2 = BSFixedStringCS_QString((a2 + 0xe0));
    Scaleform_GFx_Value_ObjectInterface_AttachMovie((uint8_t*)*(uint64_t*)(a1), (uint8_t*)*(uint64_t*)(a1 + 0x10), a0, string2, string, (int32_t)*(uint32_t*)(a2 + 0xf0), (uint8_t*)(a2 + 0xf8));
    t2 = *(uint16_t*)(a2 + 0xd4);
    if (((uint16_t)0x0 != (uint16_t)((uint16_t)t2 & (uint16_t)0xfff))) {
        t3 = *(uint64_t*)(a0 + 0x10);
        t4 = *(uint64_t*)(a0);
        setDisplayInfo = Scaleform_GFx_Value_ObjectInterface_SetDisplayInfo((uint8_t*)t4, (uint8_t*)t3, a2);
        v0 = (uint16_t)setDisplayInfo;
    } else {
        v0 = (uint16_t)((uint16_t)t2 & (uint16_t)0xfff);
    }
    return a0;
}

// @f4 0x14210d600  bsmenu/components/BSGFxDisplayObject.cpp:517
namespace ns_BSGFxDisplayObject_GotoAndPlay {
struct BSGFxDisplayObject;

struct BSGFxDisplayObject
{
	char pad00[0x8];
	unsigned __int64 pObjectInterface;
	char pad10[0x8];
	unsigned __int64 mValue;
    void GotoAndPlay(unsigned __int64 auiArg1);
};

void Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_char(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

void BSGFxDisplayObject::GotoAndPlay(unsigned __int64 frame)
{
	Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_char(pObjectInterface, mValue, frame, 0);
}
}   // namespace ns_BSGFxDisplayObject_GotoAndPlay

// @f4 0x14210d620  bsmenu/components/BSGFxDisplayObject.cpp:527
namespace ns_BSGFxDisplayObject_GotoAndStop {
void Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_char(void* target, void* context, void* value, bool flag);

// Reasoned: forwards the value to the target at 0x08 with the context at 0x18 (flag set).
struct BSGFxDisplayObject
{
    void BSGFxDisplayObject_GotoAndStop(void* value);

    uint64_t unk00;
    void*    pObjectInterface;  // 0x08
    uint64_t unk10;
    void*    mValue; // 0x18
};

void BSGFxDisplayObject::BSGFxDisplayObject_GotoAndStop(void* frame)
{
    Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_char(pObjectInterface, mValue, frame, true);
}
}   // namespace ns_BSGFxDisplayObject_GotoAndStop

// @f4 0x14210d640  bsmenu/components/BSGFxDisplayObject.cpp:522
namespace ns_BSGFxDisplayObject_GotoAndPlayI {
struct BSGFxDisplayObject;

struct BSGFxDisplayObject
{
	char pad00[0x8];
	unsigned __int64 pObjectInterface;
	char pad10[0x8];
	unsigned __int64 mValue;
    void GotoAndPlayI(unsigned int auiArg1);
};

void Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_uint(unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void BSGFxDisplayObject::GotoAndPlayI(unsigned int frame)
{
	Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_uint(pObjectInterface, mValue, (unsigned int)frame, 0);
}
}   // namespace ns_BSGFxDisplayObject_GotoAndPlayI

// @f4 0x14210d660  bsmenu/components/BSGFxDisplayObject.cpp:532
namespace ns_BSGFxDisplayObject_GotoAndStopI {
void Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_uint(void* target, void* context, uint32_t value, bool flag);

// Reasoned: forwards the value to the target at 0x08 with the context at 0x18 (flag set).
struct BSGFxDisplayObject
{
    void BSGFxDisplayObject_GotoAndStopI(uint32_t value);

    uint64_t unk00;
    void*    pObjectInterface;  // 0x08
    uint64_t unk10;
    void*    mValue; // 0x18
};

void BSGFxDisplayObject::BSGFxDisplayObject_GotoAndStopI(uint32_t frame)
{
    Scaleform_GFx_Value_ObjectInterface_GotoAndPlay_uint(pObjectInterface, mValue, frame, true);
}
}   // namespace ns_BSGFxDisplayObject_GotoAndStopI

// @f4 0x14210d680  bsmenu/components/BSGFxDisplayObject.cpp:537
namespace ns_BSGFxDisplayObject_SetText {
extern "C" const char str_empty_11[];
extern "C" const char str_text[];

struct TextBuffer {
    void* data;
    uint32_t flags;
    uint32_t unk0C;
    void* owner;
};

struct TextSource {
    void* heap;
    uint32_t flags;
    uint32_t unk0C;
    void* context;
};

class BSGFxDisplayObject {
public:
    bool BSGFxDisplayObject_SetText(const char* text);

    uint64_t unk00;
    TextSource source;
};

void* BSGFxObject_CreateManagedString(TextSource* source, TextBuffer* out, const char* text);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* heap, void* context, const char* tag, void* value, bool flag);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* data, TextBuffer* buffer, void* owner);
bool Scaleform_GFx_Value_ObjectInterface_SetText(void* heap, void* context, const char* tag, int flags);

bool BSGFxDisplayObject::BSGFxDisplayObject_SetText(const char* ptext)
{
    if (ptext && *ptext) {
        TextSource* src = &source;
        TextBuffer buffer;
        void* converted = BSGFxObject_CreateManagedString(src, &buffer, ptext);
        bool result = Scaleform_GFx_Value_ObjectInterface_SetMember(src->heap, src->context, str_text, converted, (src->flags & 0x8f) == 0xa);
        if ((bool)((buffer.flags >> 6) & 1))
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(buffer.data, &buffer, buffer.owner);
        return result;
    }
    return Scaleform_GFx_Value_ObjectInterface_SetText(source.heap, source.context, str_empty_11, 0);
}
}   // namespace ns_BSGFxDisplayObject_SetText

// @f4 0x14210d730  bsmenu/components/BSGFxDisplayObject.cpp:547
namespace ns_BSGFxDisplayObject_SetTextHTML {
struct Object;
struct BSGFxDisplayObject;
struct Object3;

struct Object
{
    unsigned char m0; // +0x0
};

struct BSGFxDisplayObject
{
    uint8_t pad0[0x8];
    void* pObjectInterface; // +0x8
    uint8_t pad10[0x8];
    void* mValue; // +0x18
    int SetTextHTML(Object* apArg2);
};

struct Object3
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);
unsigned char Scaleform_GFx_Value_ObjectInterface_SetMember(void*, void*, const char*, void*, unsigned char);
int Scaleform_GFx_Value_ObjectInterface_SetText(void*, void*, const char*, unsigned char);
void* BSGFxObject_CreateManagedString(void*, void*, Object*);

int BSGFxDisplayObject::SetTextHTML(Object* ptext)
{
    {
        StackObj30 tmp;
        if (ptext != 0 && ptext->m0 != 0)
        {
            void* result = BSGFxObject_CreateManagedString(&pObjectInterface, &tmp, ptext);
            Object3* sub = (Object3*)&pObjectInterface;
            unsigned char result2 = Scaleform_GFx_Value_ObjectInterface_SetMember(sub->m0, sub->m10, "htmlText", result, ((sub->m8 & 0x8f) == 0xa));
            if ((((uint8_t)(tmp.m8 >> 6) & 1)) != 0)
            {
                Scaleform_GFx_Value_ObjectInterface_ObjectRelease(tmp.m0, &tmp, tmp.m10);
            }
            return result2;
        }
    }
    return Scaleform_GFx_Value_ObjectInterface_SetText(pObjectInterface, mValue, " ", 1);
}
}   // namespace ns_BSGFxDisplayObject_SetTextHTML

// @f4 0x14210db50  bsmenu/components/BSGFxDisplayObject.cpp:601
namespace ns_BSGFxDisplayObject_GetDisplayObject {
struct Inner
{
    uint8_t unk00[0x60];
    void* value; // 0x60
};

struct BSGFxDisplayObject
{
    void* BSGFxDisplayObject_GetDisplayObject() const;

    uint8_t unk00[0x18];
    Inner* inner; // 0x18
};

// Returns the inner object's value.
void* BSGFxDisplayObject::BSGFxDisplayObject_GetDisplayObject() const
{
    return inner->value;
}
}   // namespace ns_BSGFxDisplayObject_GetDisplayObject

// @f4 0x14210db60  bsmenu/components/BSGFxDisplayObject.cpp:612
uint64_t Scaleform_GFx_DisplayObjectBase_GetCxform(uint64_t, uint64_t, uint64_t, uint64_t);

float BSGFxDisplayObject_GetAlphaNormalized(uint64_t self, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x60);
    const uint64_t cxform = Scaleform_GFx_DisplayObjectBase_GetCxform(value2, arg2, arg3, arg4);
    const float value4 = *reinterpret_cast<const float*>(cxform + 0xc);
    return value4;
}

// @f4 0x14210db90  bsmenu/components/BSGFxDisplayObject.cpp:619
namespace ns_BSGFxDisplayObject_GetBlendedAlpha {
extern "C" float* Scaleform_GFx_DisplayObjectBase_GetCxform(void* self);
extern "C" float real_3f800000;

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Node* unk38;
};

struct Holder {
    uint64_t unk00[12];
    Node* unk60;
};

struct BSGFxDisplayObject {
    uint64_t unk00;
    uint64_t pObjectInterface;
    uint64_t unk10;
    Holder* mValue;
};

extern "C" float BSGFxDisplayObject_GetBlendedAlpha(const BSGFxDisplayObject* self)
{
    float result = real_3f800000;
    Node* node = self->mValue->unk60;
    while (node != nullptr) {
        float* value = Scaleform_GFx_DisplayObjectBase_GetCxform(node);
        node = node->unk38;
        result *= value[3];
    }
    return result;
}
}   // namespace ns_BSGFxDisplayObject_GetBlendedAlpha

// @f4 0x14210dbe0  bsmenu/components/BSGFxDisplayObject.cpp:222
namespace ns_BSGFxDisplayObjectScopedUpdate_ctor {
namespace Scaleform
{
namespace Render
{
template <typename T>
class __declspec(align(16)) Matrix3x4
{
public:
    Matrix3x4() { SetIdentity(); }
    void SetIdentity()
    {
        memset(this, 0, sizeof(*this));
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }
    T M[3][4];
};

template <typename T>
class __declspec(align(16)) Matrix4x4
{
public:
    Matrix4x4() { SetIdentity(); }
    void SetIdentity()
    {
        memset(this, 0, sizeof(*this));
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
        M[3][3] = 1;
    }
    T M[4][4];
};

typedef Matrix3x4<float> Matrix3F;
typedef Matrix4x4<float> Matrix4F;
}

namespace GFx
{
class Value
{
public:
    class DisplayInfo
    {
    public:
        DisplayInfo() : VarsSet(0) {}

        double X;
        double Y;
        double Rotation;
        double XScale;
        double YScale;
        double Alpha;
        bool Visible;
        double Z;
        double XRotation;
        double YRotation;
        double ZScale;
        double FOV;
        Render::Matrix3F ViewMatrix3D;          // +0x60
        Render::Matrix4F ProjectionMatrix3D;    // +0x90
        int EdgeAA;                             // +0xd0
        unsigned short VarsSet;                 // +0xd4
    };

    class ObjectInterface
    {
    public:
        bool GetDisplayInfo(void* pData, DisplayInfo* pInfo) const;
    };

    bool GetDisplayInfo(DisplayInfo* pInfo) const { return pObjectInterface->GetDisplayInfo(mValue.pData, pInfo); }

    ObjectInterface* pObjectInterface;
    int Type;
    union
    {
        void* pData;
        double NValue;
    } mValue;
};
}
}

class BSGFxObject : public Scaleform::GFx::Value
{
};

class BSGFxDisplayObject : public BSGFxObject
{
public:
    virtual ~BSGFxDisplayObject();
};

class BSGFxDisplayObjectScopedUpdate
{
public:
    BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject& arDisplayObject);

    BSGFxDisplayObject& RefDisplayObject;
    Scaleform::GFx::Value::DisplayInfo BeginningDisplayInfo;   // +0x10
    Scaleform::GFx::Value::DisplayInfo DisplayInfoUpdate;      // +0xf0
};

// src: PC_PDB_2019 0x14210dbe0
BSGFxDisplayObjectScopedUpdate::BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject& arDisplayObject)
    : RefDisplayObject(arDisplayObject)
{
    RefDisplayObject.GetDisplayInfo(&BeginningDisplayInfo);
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_ctor

// @f4 0x14210dd70  bsmenu/components/BSGFxDisplayObject.cpp:506
uint64_t Scaleform_GFx_Value_ObjectInterface_SetDisplayInfo(uint64_t, uint64_t, uint64_t);

void BSGFxDisplayObjectScopedUpdate_dtor(uint64_t self)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(self + 0x1c4);
    if (static_cast<uint16_t>(0) == (static_cast<uint16_t>(static_cast<uint32_t>(value1)) & static_cast<uint16_t>(0xfff))) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x18);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    Scaleform_GFx_Value_ObjectInterface_SetDisplayInfo(value4, value3, (self + 0xf0));
    return;
}

// @f4 0x14210de30  bsmenu/components/BSGFxDisplayObject.cpp:280
namespace ns_BSGFxDisplayObjectScopedUpdate_SetRotation {
// The 1e-4f tolerance.  src: literal
extern "C" float real_38d1b717;

// The magnitude of a float.  src: reasoned name
inline float Abs(float value)
{
    return value < 0.0f ? -value : value;
}

// The object whose cached value is updated.  src: reasoned name
struct BSGFxDisplayObjectScopedUpdate {
    uint8_t m_pad000[0x20];
    double BeginningDisplayInfo_Rotation;    // +0x20
    uint8_t m_pad028[0xd8];
    double DisplayInfoUpdate_Rotation;   // +0x100
    uint8_t m_pad108[0xbc];
    uint16_t DisplayInfoUpdate_VarsSet; // +0x1c4
    void SetRotation(float value);
};

// Updates the cached value when it changes by more than the tolerance.
// src: reasoned name
void BSGFxDisplayObjectScopedUpdate::SetRotation(float degrees)
{
    if (Abs(degrees - (float)BeginningDisplayInfo_Rotation) > real_38d1b717) {
        DisplayInfoUpdate_VarsSet |= 4;
        DisplayInfoUpdate_Rotation = degrees;
    }
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_SetRotation

// @f4 0x14210dfb0  bsmenu/components/BSGFxDisplayObject.cpp:356
struct BSGFxDisplayObjectScopedUpdate_SetVisible_Target
{
    uint8_t unk00[0x1c4];
    uint16_t unk1c4;
    uint8_t unk1c6;
};

extern "C" void BSGFxDisplayObjectScopedUpdate_SetVisible(BSGFxDisplayObjectScopedUpdate_SetVisible_Target* self, uint8_t val)
{
    if (val != self->unk00[0xe6])
    {
        self->unk1c4 |= 0x40;
        self->unk1c6 = val;
    }
}

// @f4 0x14210dfd0  bsmenu/components/BSGFxDisplayObject.cpp:370
namespace ns_BSGFxDisplayObjectScopedUpdate_SetXRotation {
extern float real_38d1b717;

struct BSGFxDisplayObjectScopedUpdate
{
    uint8_t unknown000[0x48];
    double BeginningDisplayInfo_XRotation;
    uint8_t unknown050[0xd8];
    double DisplayInfoUpdate_XRotation;
    uint8_t unknown130[0x94];
    uint16_t DisplayInfoUpdate_VarsSet;
    void SetXRotation(float secondValue);
};

void BSGFxDisplayObjectScopedUpdate::SetXRotation(float degrees)
{
    double firstValue = BeginningDisplayInfo_XRotation;
    float diff = degrees - (float)firstValue;
    diff = diff < 0 ? -diff : diff;
    if (diff > real_38d1b717)
    {
        DisplayInfoUpdate_VarsSet |= 0x100;
        DisplayInfoUpdate_XRotation = degrees;
    }
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_SetXRotation

// @f4 0x14210e2f0  bsmenu/components/BSGFxDisplayObject.cpp:457
namespace ns_BSGFxDisplayObjectScopedUpdate_AlignHorizontal {
template <class T>
class NiRect
{
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

class BSGFxDisplayObjectScopedUpdate;

class BSGFxDisplayObject
{
    friend class BSGFxDisplayObjectScopedUpdate;
protected:
    NiRect<float> GetBounds(const char* apRelativeTo) const;
};

struct DisplayInfo
{
    double X;
    char pad[0xd4 - 8];
    unsigned short VarsSet;
    char pad2[0xe0 - 0xd6];
};

class BSGFxDisplayObjectScopedUpdate
{
public:
    enum HORIZONTAL_ALIGNMENT
    {
        HA_LEFT = 0,
        HA_CENTER = 1,
        HA_RIGHT = 2
    };

    void AlignHorizontal(HORIZONTAL_ALIGNMENT eAlignment, float aX);

    BSGFxDisplayObject* RefDisplayObject;       // 0x00 (reference)
    char pad08[8];
    DisplayInfo BeginningDisplayInfo;           // 0x10
    DisplayInfo DisplayInfoUpdate;              // 0xf0
};

// src: PC_PDB_2019 0x14210e2f0
void BSGFxDisplayObjectScopedUpdate::AlignHorizontal(HORIZONTAL_ALIGNMENT eAlignment, float aX)
{
    NiRect<float> currentBounds = RefDisplayObject->GetBounds("_parent");
    float offset = 0.0f;
    switch (eAlignment)
    {
    case HA_LEFT:
        offset = aX - currentBounds.m_left;
        break;
    case HA_CENTER:
        offset = aX - (currentBounds.m_right + currentBounds.m_left) * 0.5f;
        break;
    case HA_RIGHT:
        offset = aX - currentBounds.m_right;
        break;
    }
    float newX = (float)BeginningDisplayInfo.X + offset;
    float delta = newX - (float)BeginningDisplayInfo.X;
    if ((delta < 0.0f ? -delta : delta) > 0.0001f)
    {
        DisplayInfoUpdate.VarsSet |= 1;
        DisplayInfoUpdate.X = newX;
    }
}
}   // namespace ns_BSGFxDisplayObjectScopedUpdate_AlignHorizontal

// @f4 0x14210e5a0
namespace ns_BSGFxDisplayObject_scalar_deleting_dtor {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const void* const BSGFxDisplayObject_vftable[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();
};

class BSGFxDisplayObject
{
public:
    void* Destroy(unsigned int flags);
    void RemoveChild(const BSGFxDisplayObject& child);

private:
    const void* const* displayVtable;
    Scaleform::GFx::Value value;
    uint64_t objectState;
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> functions;
    BSGFxDisplayObject* pParentDisplayObject;
};

// src: PC_PDB_2019 0x14210e5a0 (BSGFxDisplayObject scalar deleting destructor)
void* BSGFxDisplayObject::Destroy(unsigned int flags)
{
    displayVtable = BSGFxDisplayObject_vftable;
    if (pParentDisplayObject)
        pParentDisplayObject->RemoveChild(*this);
    functions.~BSTArray();
    value.Reset();

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace ns_BSGFxDisplayObject_scalar_deleting_dtor

// @f4 0x14210e650  Scaleform/src/gfx/gfx_player.h:1301
namespace ns_Scaleform_GFx_Value_AttachMovie {
struct Value;

struct Value
{
	unsigned __int64 pObjectInterface;
	char pad08[0x8];
	unsigned __int64 mValue;
    void AttachMovie(unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, long auiArg4, unsigned __int64 auiArg5);
};

void Scaleform_GFx_Value_ObjectInterface_AttachMovie(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

void Value::AttachMovie(unsigned __int64 pmc, unsigned __int64 symbolName, unsigned __int64 instanceName, long depth, unsigned __int64 initArgs)
{
	Scaleform_GFx_Value_ObjectInterface_AttachMovie(pObjectInterface, mValue, pmc, symbolName, instanceName, (unsigned int)depth, initArgs);
}
}   // namespace ns_Scaleform_GFx_Value_AttachMovie
