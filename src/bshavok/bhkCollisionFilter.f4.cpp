// Functions of bshavok/bhkCollisionFilter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141d88d10  bshavok/bhkCollisionFilter.cpp:118
// Private types: not yet in the shared headers.
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* str);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& other);

private:
    const char* data;
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    enum Type {
        TYPE_UNKNOWN,
        TYPE_CONSTRAINT,
        TYPE_GROUP,
        TYPE_PAIR,
        TYPE_USER
    };

    hknpCollisionFilter(Type type) : m_type(type) {}
    virtual ~hknpCollisionFilter();

    hkEnum<Type, hkUint8> m_type;
};

struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Op = BSTSingletonSDMOpStaticBuffer>
class BSTSingletonSDM {
public:
    BSTSingletonSDM();

private:
    unsigned int pad;
};

class bhkCollisionFilter : public hknpCollisionFilter, public BSTSingletonSDM<bhkCollisionFilter> {
public:
    bhkCollisionFilter();

protected:
    void InitFlags();

    unsigned int uiNextGroup;
    unsigned int uiPartFlagA[32];
    unsigned int uiLayerGroupA[64];
    unsigned __int64 iLayerFlagA[64];
    unsigned __int64 ulTriggerVolume;
    unsigned __int64 ulSensor;
    BSFixedString LayerNameA[64];
    unsigned int uiLayerDebugColorA[64];
    BSFixedString BipPartNameA[32];
};

// pinstanceS
extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
// pLayerNameAS
extern const char* pLayerNameAS[47];
// pBipPartNameAS
extern const char* pBipPartNameAS[29];

template <>
inline BSTSingletonSDM<bhkCollisionFilter>::BSTSingletonSDM()
{
    BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter = static_cast<bhkCollisionFilter*>(this);
}

// src: PC_PDB_2019 0x141d88d10
bhkCollisionFilter::bhkCollisionFilter()
    : hknpCollisionFilter(TYPE_USER), uiNextGroup(10), ulTriggerVolume(0), ulSensor(0)
{
    for (int i = 0; i < 47; i++)
        LayerNameA[i] = BSFixedString(pLayerNameAS[i]);
    for (int i = 0; i < 29; i++)
        BipPartNameA[i] = BSFixedString(pBipPartNameAS[i]);
    InitFlags();
}
