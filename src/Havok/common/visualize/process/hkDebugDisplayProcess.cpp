// Functions of Havok/common/visualize/process/hkDebugDisplayProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include "havok_base.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x1418e9ea0  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:33
namespace ns_hkDebugDisplayProcess_ctor {
extern int hkDebugDisplayProcess_m_tag;
extern void* hkSingleton_hkDebugDisplay_s_instance;

extern void* hkDebugDisplayProcess_vftable_hkReferencedObject;
extern void* hkDebugDisplayProcess_vftable_hkProcess;
extern void* hkDebugDisplayProcess_vftable_hkDebugDisplayHandler;

void hkDebugDisplayProcess_registerProcess();
void hkDebugDisplay_addDebugDisplayHandler(void* list, void* item);

struct hkDebugDisplayProcess
{
    void* vtable0;
    uint32_t m_memSizeAndRefCount;
    uint32_t unk0c;
    void* vtable10;
    uint8_t m_selectable;
    uint8_t unk19[0x27];
    void* vtable40;
};

hkDebugDisplayProcess* hkDebugDisplayProcess_ctor(hkDebugDisplayProcess* object)
{
    object->m_memSizeAndRefCount = 0xffff0001;
    object->m_selectable = 1;
    object->vtable0 = &hkDebugDisplayProcess_vftable_hkReferencedObject;
    object->vtable10 = &hkDebugDisplayProcess_vftable_hkProcess;
    object->vtable40 = &hkDebugDisplayProcess_vftable_hkDebugDisplayHandler;

    if (hkDebugDisplayProcess_m_tag == 0)
        hkDebugDisplayProcess_registerProcess();

    hkDebugDisplay_addDebugDisplayHandler(hkSingleton_hkDebugDisplay_s_instance, &object->vtable40);
    return object;
}
}   // namespace ns_hkDebugDisplayProcess_ctor

// @f4 0x1418e9f10  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:47
extern uint8_t hkBaseObject_vftable[];
extern uint8_t hkDebugDisplayHandler_vftable[];
extern uint8_t hkProcess_vftable[];
extern uint8_t hkDebugDisplayProcess_vftable_hkReferencedObject[];
extern uint8_t hkDebugDisplayProcess_vftable_hkProcess[];
extern uint8_t hkDebugDisplayProcess_vftable_hkDebugDisplayHandler[];
extern uint64_t hkSingleton_hkDebugDisplay_s_instance;
extern void hkDebugDisplay_removeDebugDisplayHandler(uint64_t, uint64_t);

void hkDebugDisplayProcess_dtor(uint64_t *self)
{
  *self = reinterpret_cast<uint64_t>(hkDebugDisplayProcess_vftable_hkReferencedObject);
  self[2] = reinterpret_cast<uint64_t>(hkDebugDisplayProcess_vftable_hkProcess);
  self[8] = reinterpret_cast<uint64_t>(hkDebugDisplayProcess_vftable_hkDebugDisplayHandler);
  hkDebugDisplay_removeDebugDisplayHandler((uint64_t)(hkSingleton_hkDebugDisplay_s_instance), (uint64_t)(self + 8));
  self[8] = reinterpret_cast<uint64_t>(hkDebugDisplayHandler_vftable);
  self[2] = reinterpret_cast<uint64_t>(hkProcess_vftable);
  *self = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  return;
}

// @f4 0x1418e9f80  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:27
namespace ns_hkDebugDisplayProcess_create {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkDebugDisplayProcess_ctor(uint64_t);

int64_t hkDebugDisplayProcess_create(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x48));
  if (value1 != 0) {
    value1 = hkDebugDisplayProcess_ctor((uint64_t)(value1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace ns_hkDebugDisplayProcess_create

// @f4 0x1418e9fd0  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:42
extern int hkDebugDisplayProcess_m_tag;
extern void* hkSingleton_hkProcessFactory_s_instance;
void hkDebugDisplayProcess_create();
int hkProcessFactory_registerProcess(void*, const char*, void (*)());

void hkDebugDisplayProcess_registerProcess()
{
    hkDebugDisplayProcess_m_tag = hkProcessFactory_registerProcess(hkSingleton_hkProcessFactory_s_instance, "Debug Display", hkDebugDisplayProcess_create);
}

// @f4 0x1418ea000  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:52
namespace ns_hkDebugDisplayProcess_addGeometry {
struct hkDebugDisplayProcess;
struct hkDebugDisplayHandler;

struct hkDebugDisplayProcess
{
    hkDebugDisplayHandler* m0; // +0x0
};

struct hkDebugDisplayHandler
{
    virtual void vf0();
    virtual void vf1(void*, void*, void*, void*, int, void*, int);
};


void* hkDebugDisplayProcess_addGeometry(hkDebugDisplayProcess* apArg1, void* apArg2, void* geometries, void* transform, void* id, int tag, void* shapeIdHint)
{
    (((hkDebugDisplayProcess*)((uint8_t*)apArg1 - 0x10))->m0)->vf1(apArg2, geometries, transform, id, tag, shapeIdHint, 0);
    return apArg2;
}
}   // namespace ns_hkDebugDisplayProcess_addGeometry

// @f4 0x1418ea050  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:57
namespace ns_hkDebugDisplayProcess_addGeometryInstance {
struct Object;
struct hkDebugDisplayHandler;

struct Object
{
    hkDebugDisplayHandler* m0; // +0x0
};

struct hkDebugDisplayHandler
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void addGeometryInstance(void*, void*, void*, void*, int, void*);
};


void* hkDebugDisplayProcess_addGeometryInstance(Object* apArg1, void* apArg2, void* instID, void* transform, void* id, int tag, void* shapeIdHint)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->addGeometryInstance(apArg2, instID, transform, id, tag, shapeIdHint);
    return apArg2;
}
}   // namespace ns_hkDebugDisplayProcess_addGeometryInstance

// @f4 0x1418ea0a0  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:62
namespace ns_hkDebugDisplayProcess_setGeometryPickable {
// src: PC_PDB_2019 0x1418ea0a0
// hkDebugDisplayProcess::setGeometryPickable: pass the request on to the display
// handler the process wraps.



class hkDebugDisplayHandler;


class hkProcess
{
public:
	virtual void func00(int unused);
	int unk08;
	int unk0c;
	int unk10;
	int unk14;
	int unk18;
	int unk1c;
	hkDebugDisplayHandler* m_displayHandler;
	int unk28;
	int unk2c;
};

class hkDebugDisplayHandler
{
public:
	virtual hkResult func00(int unused);
	virtual hkResult func01(int unused);
	virtual hkResult func02(int unused);
	virtual hkResult addGeometryInstance(int unused);
	virtual hkResult setGeometryPickable(hkBool isPickable, unsigned __int64 id, int tag);
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
};

hkResult hkDebugDisplayHandler::setGeometryPickable(hkBool isPickable, unsigned __int64 id, int tag)
{
	// The wrapped display handler sits 0x10 bytes before this interface in the process.
	hkDebugDisplayProcess* process = (hkDebugDisplayProcess*)((char*)this - 0x40);
	return process->m_displayHandler->setGeometryPickable(isPickable, id, tag);
}
}   // namespace ns_hkDebugDisplayProcess_setGeometryPickable

// @f4 0x1418ea0d0  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:78
namespace ns_hkDebugDisplayProcess_setGeometryVisibility {


class hkDebugDisplayHandler
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual hkResult setGeometryVisibility(int geometryIndex, bool isVisible, unsigned __int64 id, int tag);
};

class hkProcess
{
public:
    virtual ~hkProcess();
    char pad08[0x18];
    hkDebugDisplayHandler* m_displayHandler;    // 0x20 within hkProcess
    char pad28[8];
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    // src: PC_PDB_2019 0x1418ea0d0
    virtual hkResult setGeometryVisibility(int geometryIndex, bool isVisible, unsigned __int64 id, int tag);
};

hkResult hkDebugDisplayProcess::setGeometryVisibility(int geometryIndex, bool isVisible, unsigned __int64 id, int tag)
{
    return m_displayHandler->setGeometryVisibility(geometryIndex, isVisible, id, tag);
}
}   // namespace ns_hkDebugDisplayProcess_setGeometryVisibility

// @f4 0x1418ea110  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:83
namespace ns_hkDebugDisplayProcess_setGeometryColor {
struct hkDebugDisplayHandler
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void addGeometryInstance() = 0;
    virtual void setGeometryPickable() = 0;
    virtual void setGeometryVisibility() = 0;
    virtual void setGeometryTransparency(unsigned __int64 alphaBits, unsigned __int64 id, int tag, int extra) = 0;
};

class hkDebugDisplayProcess
{
public:
    virtual unsigned __int64 setGeometryTransparency(unsigned __int64 alphaBits, unsigned __int64 id, int tag, int extra);
};

// src: PC_PDB_2019 0x1418ea110
unsigned __int64 hkDebugDisplayProcess::setGeometryTransparency(unsigned __int64 alphaBits, unsigned __int64 color, int id, int tag)
{
    hkDebugDisplayHandler* target = *(hkDebugDisplayHandler**)((char*)this - 0x10);
    target->setGeometryTransparency(alphaBits, color, id, tag);
    return alphaBits;
}
}   // namespace ns_hkDebugDisplayProcess_setGeometryColor

// @f4 0x1418ea140  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:88
namespace ns_hkDebugDisplayProcess_setGeometryTransparency {
struct Result
{
    int m_enum;
    Result() {}
};

struct hkDebugDisplayHandler
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual Result setGeometryTransparency(float alpha, uint64_t id, int tag);
};

struct Process
{
    hkDebugDisplayHandler* m0; // +0x0
};

struct hkDebugDisplayProcess
{
    virtual Result hkDebugDisplayProcess_setGeometryTransparency(float alpha, uint64_t id, int tag);
};

Result hkDebugDisplayProcess::hkDebugDisplayProcess_setGeometryTransparency(float alpha, uint64_t id, int tag)
{
    return ((Process*)((uint8_t*)this - 0x10))->m0->setGeometryTransparency(alpha, id, tag);
}
}   // namespace ns_hkDebugDisplayProcess_setGeometryTransparency

// @f4 0x1418ea170  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:93
// src: PC_PDB_2019 0x1418ea170
// Forwards a geometry update to the wrapped display handler.



struct DisplayHandler
{
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual void reserved4() = 0;
    virtual void reserved5() = 0;
    virtual void reserved6() = 0;
    virtual void reserved7() = 0;
    virtual void reserved8() = 0;
    virtual void* updateGeometry(hkMatrix4f const& transform, unsigned __int64 id, int tag, int a5) = 0;
};

struct HandlerHolder
{
    DisplayHandler* m_handler;
    long long unk08;
};

void* hkDebugDisplayProcess_updateGeometry_hkTransformf(char* self, hkMatrix4f const& transform, unsigned __int64 id, int tag, int a5)
{
    HandlerHolder* holder = (HandlerHolder*)(self - 0x10);
    holder->m_handler->updateGeometry(transform, id, tag, a5);
    return (void*)&transform;
}

// @f4 0x1418ea1a0  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:98
struct VObj {
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void f4() {}
    virtual void f5() {}
    virtual void f6() {}
    virtual void f7() {}
    virtual void f8(void* a, __int64 b, int c, int d) {}
};

// src: PC_PDB_2019 0x1418ea1a0
void* hkDebugDisplayProcess_updateGeometry_hkMatrix4f(char* p, void* a2, __int64 a3, int a4, int a5) {
    VObj* obj = *reinterpret_cast<VObj**>(p - 0x10);
    obj->f8(a2, a3, a4, a5);
    return a2;
}

// @f4 0x1418ea1d0  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:103
namespace ns_hkDebugDisplayProcess_skinGeometry {
struct Object;
struct hkDebugDisplayHandler;

struct Object
{
    hkDebugDisplayHandler* m0; // +0x0
};

struct hkDebugDisplayHandler
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void vf8();
    virtual void vf9();
    virtual void updateGeometries();
    virtual void skinGeometry(void*, void*, void*, void*, int, void*, int);
};


void* hkDebugDisplayProcess_skinGeometry(Object* apArg1, void* apArg2, void* ids, void* numIds, void* poseModel, int numPoseModel, void* worldFromModel, int tag)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->skinGeometry(apArg2, ids, numIds, poseModel, numPoseModel, worldFromModel, tag);
    return apArg2;
}
}   // namespace ns_hkDebugDisplayProcess_skinGeometry

// @f4 0x1418ea220  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:108
namespace ns_hkDebugDisplayProcess_removeGeometry {
// src: PC_PDB_2019 0x1418ea220

extern int hkDebugDisplayProcess_m_tag;

struct hkDebugDisplayTarget
{
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void addGeometryInstance();
	virtual void setGeometryPickable();
	virtual void setGeometryVisibility();
	virtual void setGeometryColor();
	virtual void setGeometryTransparency();
	virtual void slot08();
	virtual void slot09();
	virtual void updateGeometries();
	virtual void skinGeometry();
	virtual void addTextureSearchPath();
	virtual void clearTextureSearchPaths();
	virtual unsigned __int64 removeGeometry(unsigned __int64 id, int tag, int context, unsigned __int64 shapeIdHint);
};

// The part of hkDebugDisplayProcess that holds the display pointer, just before the handler base.
struct hkDebugDisplayProcessCore
{
	hkDebugDisplayTarget* m_display;
	int m_unk08;
	int m_unk0c;
};

struct hkDebugDisplayHandler
{
	virtual void handler00();
	virtual void handler01();
	virtual void handler02();
	virtual void handler03();
	virtual void handler04();
	virtual void handler05();
	virtual void handler06();
	virtual void handler07();
	virtual void handler08();
	virtual void handler09();
	virtual void handler10();
	virtual void handler11();
	virtual void handler12();
	virtual void handler13();
	virtual unsigned __int64 removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint, unsigned __int64 shapeData);
};

class hkDebugDisplayProcess : public hkDebugDisplayHandler
{
public:
	virtual unsigned __int64 removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint, unsigned __int64 shapeData);
};

unsigned __int64 hkDebugDisplayProcess::removeGeometry(unsigned __int64 id, int tag, unsigned __int64 shapeIdHint, unsigned __int64 shapeData)
{
	hkDebugDisplayProcessCore* owner = (hkDebugDisplayProcessCore*)((char*)this - 0x10);
	owner->m_display->removeGeometry(id, tag, hkDebugDisplayProcess_m_tag, shapeData);
	return id;
}
}   // namespace ns_hkDebugDisplayProcess_removeGeometry

// @f4 0x1418ea260  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:113
namespace ns_hkDebugDisplayProcess_updateCamera {



class hkDebugDisplayHandler
{
public:
    virtual void h0();
    virtual void h1();
    virtual void h2();
    virtual void h3();
    virtual void h4();
    virtual void h5();
    virtual void h6();
    virtual void h7();
    virtual void h8();
    virtual void h9();
    virtual void h10();
    virtual void h11();
    virtual void h12();
    virtual void h13();
    virtual void h14();
    virtual hkResult updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up, float nearPlane, float farPlane, float fov, const char* name);
};

class hkProcessHandler;
class hkProcess
{
public:
    virtual void p0();
    char pad08[0x20 - 8];
    hkDebugDisplayHandler* m_displayHandler;    // 0x30 in the object
    hkProcessHandler* m_pad28;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual hkResult updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up, float nearPlane, float farPlane, float fov, const char* name);
};

// src: PC_PDB_2019 0x1418ea260
hkResult hkDebugDisplayProcess::updateCamera(const hkVector4f& from, const hkVector4f& to, const hkVector4f& up, float nearPlane, float farPlane, float fov, const char* name)
{
    return m_displayHandler->updateCamera(from, to, up, nearPlane, farPlane, fov, name);
}
}   // namespace ns_hkDebugDisplayProcess_updateCamera

// @f4 0x1418ea2d0  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:118
namespace ns_hkDebugDisplayProcess_displayPoint {
struct hkDebugDisplayHandler {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual hkResult* displayPoint(hkResult* ret, const hkVector4f& position, unsigned int color, int id, int tag);
};
hkResult* hkDebugDisplayProcess_displayPoint(char* thiz, hkResult* ret, const hkVector4f& position, unsigned int color, int id, int tag) {
    hkDebugDisplayHandler* t = *(hkDebugDisplayHandler**)(thiz - 0x10);
    t->displayPoint(ret, position, color, id, tag);
    return ret;
}
}   // namespace ns_hkDebugDisplayProcess_displayPoint

// @f4 0x1418ea310  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:123
namespace ns_hkDebugDisplayProcess_displayLine {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev



class hkDebugDisplayHandler
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void vf8();
    virtual void vf9();
    virtual void updateGeometries();
    virtual void skinGeometry();
    virtual void addTextureSearchPath();
    virtual void clearTextureSearchPaths();
    virtual void removeGeometry();
    virtual void updateCamera();
    virtual void displayPoint();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
};


class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkProcessHandler;
class hkProcess
{
public:
    virtual ~hkProcess();
    bool m_selectable;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessHandler* m_processHandler;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
};

// src: PC_PDB_2019 0x1418ea310
hkResult hkDebugDisplayProcess::displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag)
{
    return m_displayHandler->displayLine(start, end, color, id, tag);
}
}   // namespace ns_hkDebugDisplayProcess_displayLine

// @f4 0x1418ea360  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:128
namespace ns_hkDebugDisplayProcess_displayTriangle {
struct Object;
struct hkDebugDisplayHandler;

struct Object
{
    hkDebugDisplayHandler* m0; // +0x0
};

struct hkDebugDisplayHandler
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void vf8();
    virtual void vf9();
    virtual void updateGeometries();
    virtual void skinGeometry();
    virtual void addTextureSearchPath();
    virtual void clearTextureSearchPaths();
    virtual void removeGeometry();
    virtual void updateCamera();
    virtual void displayPoint();
    virtual void displayLine();
    virtual void displayTriangle(void*, void*, void*, void*, int, int, int);
};


void* hkDebugDisplayProcess_displayTriangle(Object* apArg1, void* apArg2, void* a, void* b, void* c, int color, int id, int tag)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->displayTriangle(apArg2, a, b, c, color, id, tag);
    return apArg2;
}
}   // namespace ns_hkDebugDisplayProcess_displayTriangle

// @f4 0x1418ea3b0  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:133
namespace ns_hkDebugDisplayProcess_displayPoint2d {
struct hkDebugDisplayHandler {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20();
    virtual hkResult* displayPoint2d(hkResult* ret, const hkVector4f& position, unsigned int color, int id, int tag);
};
hkResult* hkDebugDisplayProcess_displayPoint2d(char* thiz, hkResult* ret, const hkVector4f& position, unsigned int color, int id, int tag) {
    hkDebugDisplayHandler* t = *(hkDebugDisplayHandler**)(thiz - 0x10);
    t->displayPoint2d(ret, position, color, id, tag);
    return ret;
}
}   // namespace ns_hkDebugDisplayProcess_displayPoint2d

// @f4 0x1418ea3f0  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:138
namespace ns_hkDebugDisplayProcess_displayLine2d {
struct Object;
struct hkDebugDisplayHandler;

struct Object
{
    hkDebugDisplayHandler* m0; // +0x0
};

struct hkDebugDisplayHandler
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void vf8();
    virtual void vf9();
    virtual void updateGeometries();
    virtual void skinGeometry();
    virtual void addTextureSearchPath();
    virtual void clearTextureSearchPaths();
    virtual void removeGeometry();
    virtual void updateCamera();
    virtual void displayPoint();
    virtual void displayLine();
    virtual void displayTriangle();
    virtual void displayText();
    virtual void display3dText();
    virtual void displayPoint2d();
    virtual void displayLine2d(void*, void*, void*, int, int, int);
};


void* hkDebugDisplayProcess_displayLine2d(Object* apArg1, void* apArg2, void* start, void* end, int color, int id, int tag)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->displayLine2d(apArg2, start, end, color, id, tag);
    return apArg2;
}
}   // namespace ns_hkDebugDisplayProcess_displayLine2d

// @f4 0x1418ea440  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:143
namespace ns_hkDebugDisplayProcess_displayTriangle2d {



class hkDebugDisplayHandler
{
public:
    virtual void h0();
    virtual void h1();
    virtual void h2();
    virtual void h3();
    virtual void h4();
    virtual void h5();
    virtual void h6();
    virtual void h7();
    virtual void h8();
    virtual void h9();
    virtual void h10();
    virtual void h11();
    virtual void h12();
    virtual void h13();
    virtual void h14();
    virtual void h15();
    virtual void h16();
    virtual void h17();
    virtual void h18();
    virtual void h19();
    virtual void h20();
    virtual void h21();
    virtual void h22();
    virtual hkResult displayTriangle2d(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, unsigned int color, int id, int tag);
};

class hkProcessHandler;
class hkProcess
{
public:
    virtual void p0();
    char pad08[0x20 - 8];
    hkDebugDisplayHandler* m_displayHandler;    // 0x30 in the object
    hkProcessHandler* m_pad28;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual hkResult displayTriangle2d(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, unsigned int color, int id, int tag);
};

// src: PC_PDB_2019 0x1418ea440
hkResult hkDebugDisplayProcess::displayTriangle2d(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, unsigned int color, int id, int tag)
{
    return m_displayHandler->displayTriangle2d(a, b, c, color, id, tag);
}
}   // namespace ns_hkDebugDisplayProcess_displayTriangle2d

// @f4 0x1418ea490  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:148
namespace ns_hkDebugDisplayProcess_displayText2d {



class hkDebugDisplayHandler {
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void reserved2();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void reserved8();
    virtual void reserved9();
    virtual void updateGeometries();
    virtual void skinGeometry();
    virtual void addTextureSearchPath();
    virtual void clearTextureSearchPaths();
    virtual void removeGeometry();
    virtual void updateCamera();
    virtual void displayPoint();
    virtual void displayLine();
    virtual void displayTriangle();
    virtual void displayText();
    virtual void display3dText();
    virtual void displayPoint2d();
    virtual void displayLine2d();
    virtual void displayTriangle2d();
    virtual hkResult displayText2d(const char* text, const hkVector4f& pos, float sizeScale, unsigned int color, int id, int tag);
};

class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkProcessHandler;
class hkProcess {
public:
    virtual ~hkProcess();
    void* m_inStream;
    hkDisplaySerializeIStream* m_outStream;
    hkDisplaySerializeOStream* m_processContext;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessHandler* m_objectSerializer;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler {
public:
    virtual hkResult displayText2d(const char* text, const hkVector4f& pos, float sizeScale, unsigned int color, int id, int tag);
};

// src: PC_PDB_2019 0x1418ea490
hkResult hkDebugDisplayProcess::displayText2d(const char* text, const hkVector4f& pos, float sizeScale, unsigned int color, int id, int tag) {
    return m_displayHandler->displayText2d(text, pos, sizeScale, color, id, tag);
}
}   // namespace ns_hkDebugDisplayProcess_displayText2d

// @f4 0x1418ea4e0  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:153
namespace ns_hkDebugDisplayProcess_displayText {
// hkDebugDisplayProcess::displayText: forwards the text to the process's display handler.
// src: symbol map (?displayText@hkDebugDisplayProcess@@UEAA?AUhkResult@@PEBDIHH@Z)





class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void v08();
    virtual void v10();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void v40();
    virtual void v48();
    virtual void updateGeometries();
    virtual void skinGeometry();
    virtual void addTextureSearchPath();
    virtual void clearTextureSearchPaths();
    virtual void removeGeometry();
    virtual void updateCamera();
    virtual void displayPoint();
    virtual void displayLine();
    virtual void displayTriangle();
    virtual hkResult displayText(const char* text, unsigned int color, int id, int tag);
};

class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkProcessHandler;
class hkProcess
{
public:
    virtual ~hkProcess();

    void* m_inStream;
    hkDisplaySerializeIStream* m_outStream;
    hkDisplaySerializeOStream* m_processHandler;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessHandler* m_unk28;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual hkResult displayText(const char* text, unsigned int color, int id, int tag);
};

hkResult hkDebugDisplayProcess::displayText(const char* text, unsigned int color, int id, int tag)
{
    return m_displayHandler->displayText(text, color, id, tag);
}
}   // namespace ns_hkDebugDisplayProcess_displayText

// @f4 0x1418ea520  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:158
namespace ns_hkDebugDisplayProcess_display3dText {
struct Object;
struct hkDebugDisplayHandler;

struct Object
{
    hkDebugDisplayHandler* m0; // +0x0
};

struct hkDebugDisplayHandler
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void vf8();
    virtual void vf9();
    virtual void updateGeometries();
    virtual void skinGeometry();
    virtual void addTextureSearchPath();
    virtual void clearTextureSearchPaths();
    virtual void removeGeometry();
    virtual void updateCamera();
    virtual void displayPoint();
    virtual void displayLine();
    virtual void displayTriangle();
    virtual void displayText();
    virtual void display3dText(void*, void*, void*, int, int, int);
};


void* hkDebugDisplayProcess_display3dText(Object* apArg1, void* apArg2, void* text, void* pos, int color, int id, int tag)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->display3dText(apArg2, text, pos, color, id, tag);
    return apArg2;
}
}   // namespace ns_hkDebugDisplayProcess_display3dText

// @f4 0x1418ea570  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:163
namespace ns_hkDebugDisplayProcess_displayAnnotation {
// Virtual handler reached through a back-pointer stored 0x10 before this
// sub-object; the forwarded method lives at vtable byte offset 0xc8 (slot 25).
class hkDebugDisplayHandler {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void v08();
    virtual void v09();
    virtual void updateGeometries();
    virtual void skinGeometry();
    virtual void addTextureSearchPath();
    virtual void clearTextureSearchPaths();
    virtual void removeGeometry();
    virtual void updateCamera();
    virtual void displayPoint();
    virtual void displayLine();
    virtual void displayTriangle();
    virtual void displayText();
    virtual void display3dText();
    virtual void displayPoint2d();
    virtual void displayLine2d();
    virtual void displayTriangle2d();
    virtual void displayText2d();
    virtual void displayAnnotation(void* arg2, int arg3, int arg4, int arg5);
};

struct Holder {
    hkDebugDisplayHandler* handler;   // +0x00
};

struct SubObject {
    unsigned long long opaque;
};

// src: PC_PDB_2019 0x1418ea570
void* hkDebugDisplayProcess_displayAnnotation(SubObject* self, void* arg2, int text, int id, int tag)
{
    Holder* holder = (Holder*)((char*)self - 0x10);
    holder->handler->displayAnnotation(arg2, text, id, tag);
    return arg2;
}
}   // namespace ns_hkDebugDisplayProcess_displayAnnotation

// @f4 0x1418ea5a0  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:68
namespace ns_hkDebugDisplayProcess_displayGeometry_hkTransformf {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct hkDebugDisplayHandler;

struct Object
{
    hkDebugDisplayHandler* m0; // +0x0
};

struct hkDebugDisplayHandler
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void vf8();
    virtual void vf9();
    virtual void updateGeometries();
    virtual void skinGeometry();
    virtual void addTextureSearchPath();
    virtual void clearTextureSearchPaths();
    virtual void removeGeometry();
    virtual void updateCamera();
    virtual void displayPoint();
    virtual void displayLine();
    virtual void displayTriangle();
    virtual void displayText();
    virtual void display3dText();
    virtual void displayPoint2d();
    virtual void displayLine2d();
    virtual void displayTriangle2d();
    virtual void displayText2d();
    virtual void displayAnnotation();
    virtual void displayBone();
    virtual void vf27();
    virtual void vf28(void*, void*, void*, int, int, int);
};


// src: PC_PDB_2019 names this hkDebugDisplayProcess::displayGeometry (the overload with a transform); that member
// name is already bound to another address in the shared map, so the placeholder stays
void* hkDebugDisplayProcess_displayGeometry_hkTransformf(Object* apArg1, void* apArg2, void* geometries, void* transform, int color, int id, int tag)
{
    (((Object*)((uint8_t*)apArg1 - 0x10))->m0)->vf28(apArg2, geometries, transform, color, id, tag);
    return apArg2;
}
}   // namespace ns_hkDebugDisplayProcess_displayGeometry_hkTransformf

// @f4 0x1418ea5f0  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:73
namespace ns_hkDebugDisplayProcess_displayGeometry {
struct hkDebugDisplayHandler {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); virtual void s26();
    virtual hkResult* displayGeometry(hkResult* ret, const hkVector4f& position, unsigned int color, int id, int tag);
};
hkResult* hkDebugDisplayProcess_displayGeometry(char* thiz, hkResult* ret, const hkVector4f& geometries, unsigned int color, int id, int tag) {
    hkDebugDisplayHandler* t = *(hkDebugDisplayHandler**)(thiz - 0x10);
    t->displayGeometry(ret, geometries, color, id, tag);
    return ret;
}
}   // namespace ns_hkDebugDisplayProcess_displayGeometry

// @f4 0x1418ea630  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:168
namespace ns_hkDebugDisplayProcess_sendMemStatsDump {

class hkDebugDisplayHandler
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void updateGeometries();
    virtual void skinGeometry();
    virtual void addTextureSearchPath();
    virtual void clearTextureSearchPaths();
    virtual void removeGeometry();
    virtual void updateCamera();
    virtual void displayPoint();
    virtual void displayLine();
    virtual void displayTriangle();
    virtual void displayText();
    virtual void display3dText();
    virtual void displayPoint2d();
    virtual void displayLine2d();
    virtual void displayTriangle2d();
    virtual void displayText2d();
    virtual void displayAnnotation();
    virtual void displayBone();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual hkResult holdImmediate();
};


class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkProcessHandler;
class hkProcess
{
public:
    virtual ~hkProcess();

    void* unk08;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessHandler* m_processHandler;
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual hkResult holdImmediate();
};

// src: PC_PDB_2019 0x1418ea630
hkResult hkDebugDisplayProcess::holdImmediate()
{
    return m_displayHandler->holdImmediate();
}
}   // namespace ns_hkDebugDisplayProcess_sendMemStatsDump

// @f4 0x1418ea660  Havok/common/visualize/process/hkDebugDisplayProcess.cpp:173
namespace ns_hkDebugDisplayProcess_holdImmediate {
struct hkDebugDisplayHandler {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void addGeometryInstance();
    virtual void setGeometryPickable();
    virtual void setGeometryVisibility();
    virtual void setGeometryColor();
    virtual void setGeometryTransparency();
    virtual void unk40();
    virtual void unk48();
    virtual void updateGeometries();
    virtual void skinGeometry();
    virtual void addTextureSearchPath();
    virtual void clearTextureSearchPaths();
    virtual void removeGeometry();
    virtual void updateCamera();
    virtual void displayPoint();
    virtual void displayLine();
    virtual void displayTriangle();
    virtual void displayText();
    virtual void display3dText();
    virtual void displayPoint2d();
    virtual void displayLine2d();
    virtual void displayTriangle2d();
    virtual void displayText2d();
    virtual void displayAnnotation();
    virtual void displayBone();
    virtual void unkd8();
    virtual void unke0();
    virtual void sendMemStatsDump();
    virtual void holdImmediate();
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    hkDebugDisplayHandler* object;
};

void* hkDebugDisplayProcess_holdImmediate(Holder* holder, void* arg)
{
    hkDebugDisplayHandler* object = *(hkDebugDisplayHandler**)((unsigned char*)holder - 0x10);
    object->holdImmediate();
    return arg;
}
}   // namespace ns_hkDebugDisplayProcess_holdImmediate

// @f4 0x1418ea6d0  Havok/common/visualize/process/hkDebugDisplayProcess.h:22
namespace ns_hkDebugDisplayProcess_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkDebugDisplayProcess_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkDebugDisplayProcess_operator_new

// @f4 0x1418ea700  Havok/common/visualize/process/hkDebugDisplayProcess.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkDebugDisplayProcess_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418ea750  Havok/common/visualize/hkProcess.h:31
namespace ns_hkProcess_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkProcess_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x30));
  }
  return;
}
}   // namespace ns_hkProcess_operator_delete

// @f4 0x1418ea784
namespace ns_hkDebugDisplayProcess_vector_deleting_dtor {
struct hkDebugDisplayProcessPrimaryBase {
    virtual ~hkDebugDisplayProcessPrimaryBase();
    char pad[0x8];
};

struct hkDebugDisplayProcessSecondaryBase {
    virtual ~hkDebugDisplayProcessSecondaryBase();
};

class hkDebugDisplayProcess : public hkDebugDisplayProcessPrimaryBase, public hkDebugDisplayProcessSecondaryBase {
public:
    // src: RTTI 0x1418ea784
    virtual ~hkDebugDisplayProcess();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<hkDebugDisplayProcess>();
}   // namespace ns_hkDebugDisplayProcess_vector_deleting_dtor

// @f4 0x1418ea790
namespace ns_hkDebugDisplayProcess_vector_deleting_dtor_2 {
// src: PC_PDB_2019 0x1418ea790
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;
class hkProcessHandler;

class hkProcess
{
public:
    virtual void getConsumableCommands(unsigned char*& commands, int& numCommands);

    hkBool m_selectable;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessHandler* m_processHandler;
};

// src: RTTI hkDebugDisplayProcess
class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
};

class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayProcess();
    void operator delete(void* object, size_t size);
};

// src: RTTI hkDebugDisplayProcess, deleting destructor for the display handler base
hkDebugDisplayProcess::~hkDebugDisplayProcess()
{
}
}   // namespace ns_hkDebugDisplayProcess_vector_deleting_dtor_2

// @f4 0x1418ea7a0
namespace ns_hkDebugDisplayHandler_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *hkDebugDisplayHandler_vftable;

struct hkDebugDisplayHandler {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
hkDebugDisplayHandler *hkDebugDisplayHandler_scalar_deleting_dtor(hkDebugDisplayHandler *object, unsigned char flags)
{
    object->vftable = &hkDebugDisplayHandler_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_hkDebugDisplayHandler_scalar_deleting_dtor

// @f4 0x1418ea7d0
namespace ns_hkDebugDisplayProcess_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDebugDisplayProcess_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkDebugDisplayProcess_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDebugDisplayProcess_scalar_deleting_dtor

// @f4 0x1418ea830
namespace ns_hkProcess_scalar_deleting_dtor {
// addr: 0x1400663b0
// src: RTTI


extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* hkProcess_vftable[];

struct hkMemoryAllocator
{
    virtual void Unk00();
    virtual void blockAlloc();
    virtual void BlockFree(void* p, int numBytes);
};

struct MemoryRouter
{
    uint8_t unk00[0x58];
    hkMemoryAllocator* heap;
};

struct hkProcess
{
    void* vftable;
};

hkProcess* hkProcess_scalar_deleting_dtor(hkProcess* object, uint32_t flags)
{
    object->vftable = hkProcess_vftable;

    if (flags & 1)
    {
        MemoryRouter* router = (MemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->heap->BlockFree(object, 0x30);
    }

    return object;
}
}   // namespace ns_hkProcess_scalar_deleting_dtor

// @f4 0x1418ea870  Havok/common/visualize/hkDebugDisplayHandler.h:214
namespace ns_hkDebugDisplayHandler_addGeometryHash_hkAabb {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkDebugDisplayHandler_addGeometryHash(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkDebugDisplayHandler_addGeometryHash_hkAabb

// @f4 0x1418ea880  Havok/common/visualize/hkDebugDisplayHandler.h:104
namespace ns_hkDebugDisplayHandler_addTextureSearchPath {
struct hkDebugDisplayHandler
{
    void hkDebugDisplayHandler_addTextureSearchPath();
};

void hkDebugDisplayHandler::hkDebugDisplayHandler_addTextureSearchPath()
{
}
}   // namespace ns_hkDebugDisplayHandler_addTextureSearchPath

// @f4 0x1418ea890  Havok/common/visualize/hkDebugDisplayHandler.h:107
namespace ns_hkDebugDisplayHandler_clearTextureSearchPaths {
struct hkDebugDisplayHandler
{
    void hkDebugDisplayHandler_clearTextureSearchPaths();
};

void hkDebugDisplayHandler::hkDebugDisplayHandler_clearTextureSearchPaths()
{
}
}   // namespace ns_hkDebugDisplayHandler_clearTextureSearchPaths

// @f4 0x1418ea8a0  Havok/common/visualize/hkProcess.h:70
namespace ns_hkProcess_consumeCommand {
struct hkProcess
{
    void hkProcess_consumeCommand();
};

void hkProcess::hkProcess_consumeCommand()
{
}
}   // namespace ns_hkProcess_consumeCommand

// @f4 0x1418ea8b0  Havok/common/visualize/hkDebugDisplayHandler.h:153
namespace ns_hkDebugDisplayHandler_displayAnnotation {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkDebugDisplayHandler_displayAnnotation(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkDebugDisplayHandler_displayAnnotation

// @f4 0x1418ea8c0  Havok/common/visualize/hkDebugDisplayHandler.h:156
namespace ns_hkDebugDisplayHandler_displayBone {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkDebugDisplayHandler_displayBone(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkDebugDisplayHandler_displayBone

// @f4 0x1418ea8d0  Havok/common/visualize/hkDebugDisplayHandler.h:205
unsigned char* hkDebugDisplayHandler_doesSupportHashes(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}

// @f4 0x1418ea8e0  Havok/common/visualize/hkProcess.h:66
namespace ns_hkProcess_getConsumableCommands {
class hkProcess;
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


int hkProcess_getConsumableCommands(hkProcess* apArg1, Object* commands, Object2* numCommands)
{
    commands->m0 = 0;
    numCommands->m0 = 0;
    return 0;
}
}   // namespace ns_hkProcess_getConsumableCommands

// @f4 0x1418ea8f0  Havok/common/base/object/hkSingleton.h:28
extern void* hkSingleton_hkProcessFactory_s_instance;

void* hkSingleton_hkProcessFactory_getInstance()
{
    return hkSingleton_hkProcessFactory_s_instance;
}

// @f4 0x1418ea900  Havok/common/visualize/process/hkDebugDisplayProcess.h:44
const char* hkDebugDisplayProcess_getName()
{
    return "Debug Display";
}

// @f4 0x1418ea910  Havok/common/visualize/process/hkDebugDisplayProcess.h:40
namespace ns_hkDebugDisplayProcess_getProcessTag {
// src: PC_PDB_2019 0x1418ea910
// hkDebugDisplayProcess::getProcessTag() — virtual slot 1.
// Returns the process tag held in a global.

extern int hkDebugDisplayProcess_m_tag;

class hkDebugDisplayProcess {
public:
    virtual int getProcessTag();
};

int hkDebugDisplayProcess::getProcessTag()
{
    return hkDebugDisplayProcess_m_tag;
}
}   // namespace ns_hkDebugDisplayProcess_getProcessTag

// @f4 0x1418ea920  Havok/common/visualize/hkProcess.h:44
// src: PC_PDB_2019 0x1418ea920  virtual hkProcess::ProcessType hkProcess::getType() const
int hkProcess_getType()
{
    return -1;
}

// @f4 0x1418ea930  Havok/common/visualize/hkProcess.h:82
namespace ns_hkProcess_init {
// src: PC_PDB_2019 (hkDebugDisplayHandler), 8 bytes
class hkDebugDisplayHandler {
public:
    virtual void lockForUpdate();
};

// The base handler needs no update lock.
// src: PC_PDB_2019 0x1418ea930
void hkDebugDisplayHandler::lockForUpdate()
{
}
}   // namespace ns_hkProcess_init

// @f4 0x1418ea940  Havok/common/visualize/hkProcess.h:74
namespace ns_hkProcess_isOk {

class hkOArchive {
public:
    hkBool isOk() const;
};

class hkDisplaySerializeIStream;

class hkDisplaySerializeOStream : public hkOArchive {
};

class hkDebugDisplayHandler;
class hkProcessHandler;

class hkProcess {
public:
    virtual ~hkProcess();
    virtual bool isOk();

    hkBool m_selectable;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessHandler* m_processHandler;
};

// The process is usable while it has an output stream that is still good.
// src: PC_PDB_2019 0x1418ea940
bool hkProcess::isOk()
{
    return m_outStream && m_outStream->isOk();
}
}   // namespace ns_hkProcess_isOk

// @f4 0x1418ea970  Havok/common/visualize/hkDebugDisplayHandler.h:189
namespace ns_hkDebugDisplayHandler_lockForUpdate {
struct hkDebugDisplayHandler
{
    void hkDebugDisplayHandler_lockForUpdate();
};

void hkDebugDisplayHandler::hkDebugDisplayHandler_lockForUpdate()
{
}
}   // namespace ns_hkDebugDisplayHandler_lockForUpdate

// @f4 0x1418ea980  Havok/common/visualize/hkProcess.h:85
namespace ns_hkProcess_step {
struct hkProcess
{
    void hkProcess_step();
};

void hkProcess::hkProcess_step()
{
}
}   // namespace ns_hkProcess_step

// @f4 0x1418ea990  Havok/common/visualize/hkDebugDisplayHandler.h:190
namespace ns_hkDebugDisplayHandler_unlockForUpdate {
struct hkDebugDisplayHandler
{
    void hkDebugDisplayHandler_unlockForUpdate();
};

void hkDebugDisplayHandler::hkDebugDisplayHandler_unlockForUpdate()
{
}
}   // namespace ns_hkDebugDisplayHandler_unlockForUpdate

// @f4 0x1418ea9a0  Havok/common/visualize/hkDebugDisplayHandler.h:220
namespace ns_hkDebugDisplayHandler_updateGeometryVerts {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkDebugDisplayHandler_updateGeometryVerts(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkDebugDisplayHandler_updateGeometryVerts
