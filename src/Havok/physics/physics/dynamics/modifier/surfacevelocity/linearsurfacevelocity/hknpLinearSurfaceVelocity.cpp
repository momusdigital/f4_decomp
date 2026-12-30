// Functions of Havok/physics/physics/dynamics/modifier/surfacevelocity/linearsurfacevelocity/hknpLinearSurfaceVelocity in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <algorithm>
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x1414b9c20  Havok/physics/physics/dynamics/modifier/surfacevelocity/linearsurfacevelocity/hknpLinearSurfaceVelocity.cpp:13
namespace ns_hknpLinearSurfaceVelocity_ctor_hkVector4f {
class hknpSurfaceVelocity : public hkReferencedObject {
public:
    enum Space { SPACE_LOCAL, SPACE_WORLD };

    virtual void calcSurfaceVelocity(const hkVector4f& position, const hkVector4f& normal,
                                     const hkTransformf& transform, hkVector4f* linear,
                                     hkVector4f* angular) const = 0;

};

class hknpLinearSurfaceVelocity : public hknpSurfaceVelocity {
public:
    enum ProjectMethod { PROJECT_NONE, PROJECT_ON_PLANE };

    hknpLinearSurfaceVelocity(const hkVector4f& velocity, Space space, ProjectMethod projectMethod);
    virtual void calcSurfaceVelocity(const hkVector4f& position, const hkVector4f& normal,
                                     const hkTransformf& transform, hkVector4f* linear,
                                     hkVector4f* angular) const;

private:
    hkEnum<Space, hkUint8> m_space;
    hkEnum<ProjectMethod, hkUint8> m_projectMethod;
    hkReal m_maxVelocityScale;
    hkVector4f m_velocityMeasurePlane;
    hkVector4f m_velocity;
};

// src: PC_PDB_2019 0x1414b9c20
hknpLinearSurfaceVelocity::hknpLinearSurfaceVelocity(const hkVector4f& velocity, Space space,
                                                     ProjectMethod projectMethod)
{
    static_assert(__alignof(hknpLinearSurfaceVelocity) == 16, "surface velocity vector alignment");
    static_assert(offsetof(hknpLinearSurfaceVelocity, m_velocity) == 0x30, "surface velocity layout");
    hkVector4f linearVelocity;
    linearVelocity.setXYZ_0(velocity);
    m_space = space;
    m_projectMethod = projectMethod;
    m_velocity = linearVelocity;
    m_maxVelocityScale = 4.0f;
    m_velocityMeasurePlane.setZero();
}
}   // namespace ns_hknpLinearSurfaceVelocity_ctor_hkVector4f

// @f4 0x1414b9c70  Havok/physics/physics/dynamics/modifier/surfacevelocity/linearsurfacevelocity/hknpLinearSurfaceVelocity.cpp:27
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?calcSurfaceVelocity@hknpLinearSurfaceVelocity@@UEBAXAEBVhkVector4f@@0AEBVhkTransformf@@PEAV2@2@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Modifier/SurfaceVelocity/LinearSurfaceVelocity/hknpLinearSurfaceVelocity.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hknpLinearSurfaceVelocity;
class hknpSurfaceVelocity;
class hknpSurfaceVelocity : public hkReferencedObject
{
public:
	enum Space {};
};
class hknpLinearSurfaceVelocity : public hknpSurfaceVelocity
{
public:
	enum ProjectMethod {};
	virtual void calcSurfaceVelocity(hkVector4f const & positionWs, hkVector4f const & normalWs, hkTransformf const & shapeTransform, hkVector4f * linearSurfaceVelocityWsOut, hkVector4f * angularSurfaceVelocityWsOut) const;
	hkEnum<hknpSurfaceVelocity::Space,unsigned char> m_space;
	hkEnum<hknpLinearSurfaceVelocity::ProjectMethod,unsigned char> m_projectMethod;
	float m_maxVelocityScale;
	hkVector4f m_velocityMeasurePlane;
	hkVector4f m_velocity;
};
void hknpLinearSurfaceVelocity::calcSurfaceVelocity(hkVector4f const & positionWs, hkVector4f const & normalWs, hkTransformf const & shapeTransform, hkVector4f * linearSurfaceVelocityWsOut, hkVector4f * __restrict angularSurfaceVelocityWsOut) const
{
    hkVector4f zero;
    zero.setZero();
    *angularSurfaceVelocityWsOut = zero;
    hkVector4f vel;
    if (m_space == 0)
    {
        vel._setRotatedDir(shapeTransform.getRotation(), m_velocity);
    }
    else
    {
        vel = m_velocity;
    }
    if (m_projectMethod != 0)
    {
        const hkSimdFloat32 speed = vel.length<3>();
        const hkSimdFloat32 d = normalWs.dot<3>(vel);
        vel.subMul(d, normalWs);
        hkVector4f t = vel;
        t.subMul(m_velocityMeasurePlane.dot<3>(vel), m_velocityMeasurePlane);
        hkSimdFloat32 len = t.lengthInverse<3>();
        const hkSimdFloat32 maxScale = hkSimdFloat32::fromFloat(m_maxVelocityScale);
        len.setMax(len, -maxScale);
        len.setMin(len, maxScale);
        len.mul(speed);
        vel.mul(len);
    }
    *linearSurfaceVelocityWsOut = vel;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1414b9e50  Havok/physics/physics/dynamics/modifier/surfacevelocity/linearsurfacevelocity/hknpLinearSurfaceVelocity.h:29
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpLinearSurfaceVelocity_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1414b9ea0  Havok/physics/physics/dynamics/modifier/surfacevelocity/hknpSurfaceVelocity.h:27
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpSurfaceVelocity_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1414b9f20
namespace ns_hknpLinearSurfaceVelocity_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpLinearSurfaceVelocity_scalar_deleting_dtor

// @f4 0x1414b9f80
namespace ns_hknpSurfaceVelocity_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpSurfaceVelocity_scalar_deleting_dtor
