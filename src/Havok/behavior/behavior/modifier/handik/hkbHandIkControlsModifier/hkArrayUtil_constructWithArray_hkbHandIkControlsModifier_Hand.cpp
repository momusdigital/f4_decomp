#include "f4_common.h"
#include <xmmintrin.h>

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}

typedef uint8_t hkUint8;
typedef int8_t hkInt8;
typedef uint32_t hkUint32;

class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkQuaternionf() {}
    hkQuaternionf(const hkQuaternionf& q) : m_vec(q.m_vec) {}
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }

    hkVector4f m_vec;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

class hkBool
{
public:
    char m_bool;
};

class hkbHandle;

struct hkbHandIkControlData
{
    enum HandleChangeMode
    {
    };

    hkVector4f m_targetPosition;
    hkQuaternionf m_targetRotation;
    hkVector4f m_targetNormal;
    hkbHandle* m_targetHandle;
    float m_transformOnFraction;
    float m_normalOnFraction;
    float m_fadeInDuration;
    float m_fadeOutDuration;
    float m_extrapolationTimeStep;
    float m_handleChangeSpeed;
    hkEnum<HandleChangeMode, hkInt8> m_handleChangeMode;
    hkBool m_fixUp;
};

class hkbHandIkControlsModifier
{
public:
    struct Hand
    {
        hkbHandIkControlData m_controlData;
        int m_handIndex;
        hkBool m_enable;
    };
};

class hkArrayUtil
{
public:
    // Copy-constructs n objects in place from tcopy[0..n).
    // src: PC_PDB_2019 0x141edfad0
    template<typename T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<false>)
    {
        for (int i = 0; i < n; ++i)
        {
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy[i]);
        }
    }
};

template void hkArrayUtil::constructWithArray<hkbHandIkControlsModifier::Hand>(hkbHandIkControlsModifier::Hand* t, int n,
                                                                              const hkbHandIkControlsModifier::Hand* tcopy, hkTrait::TraitBool<false>);
