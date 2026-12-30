// Functions of gamebryo/corelibs/nianimation/NiKeyBasedInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <cmath>
#include <math.h>

// @f4 0x141c2cd80  gamebryo/corelibs/nianimation/NiKeyBasedInterpolator.cpp:183
// src: PC_PDB_2019 (class names)
class NiAnimationKey {
public:
    enum KeyType {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY
    };

    float GetTime() const { return m_fTime; }
    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return reinterpret_cast<NiAnimationKey*>(reinterpret_cast<char*>(this) + uiIndex * ucKeySize);
    }

    float m_fTime;
};

// src: PC_PDB_2019 (class and member names)
class NiEulerRotKey : public NiAnimationKey {
public:
    void GetActiveTimeRange(float& fBegin, float& fEnd) const;
};

// src: PC_PDB_2019 (class name).  Reasoned: the key-channel accessors are virtual slots 60-65.
class NiKeyBasedInterpolator {
public:
    virtual ~NiKeyBasedInterpolator();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void VirtualFunction58();
    virtual void VirtualFunction59();
    virtual unsigned short GetKeyChannelCount() const;                                  // slot 60
    virtual unsigned int GetKeyCount(unsigned short usChannel) const;                   // slot 61
    virtual NiAnimationKey::KeyType GetKeyType(unsigned short usChannel) const;         // slot 62
    virtual unsigned int GetKeyContent(unsigned short usChannel) const;                 // slot 63
    virtual NiAnimationKey* GetKeyArray(unsigned short usChannel) const;                // slot 64
    virtual unsigned char GetKeyStride(unsigned short usChannel) const;                 // slot 65

    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned short usChannel) const
    {
        return GetKeyArray(usChannel)->GetKeyAt(uiIndex, GetKeyStride(usChannel));
    }

private:
    virtual void GetActiveTimeRangeImpl(float& fBeginKeyTime, float& fEndKeyTime) const;
};

// src: PC_PDB_2019 0x141c2cd80
void NiKeyBasedInterpolator::GetActiveTimeRangeImpl(float& fBeginKeyTime, float& arEnd) const
{
    fBeginKeyTime = FLT_MAX;
    arEnd = -FLT_MAX;
    const unsigned short usChannelCount = GetKeyChannelCount();
    for (unsigned short us = 0; us < usChannelCount; us++) {
        float channelBegin = FLT_MAX;
        float fEnd = -FLT_MAX;
        const unsigned int uiNumKeys = GetKeyCount(us);
        if (uiNumKeys > 0) {
            NiAnimationKey* pkBeginKey = GetKeyAt(0, us);
            NiAnimationKey* pkEndKey = GetKeyAt(uiNumKeys - 1, us);
            if (pkBeginKey && pkEndKey) {
                if (GetKeyType(us) == NiAnimationKey::EULERKEY) {
                    static_cast<NiEulerRotKey*>(pkBeginKey)->GetActiveTimeRange(channelBegin, fEnd);
                } else {
                    channelBegin = pkBeginKey->GetTime();
                    fEnd = pkEndKey->GetTime();
                }
            }
        }
        fBeginKeyTime = channelBegin < fBeginKeyTime ? channelBegin : fBeginKeyTime;
        arEnd = fEnd > arEnd ? fEnd : arEnd;
    }
}

// @f4 0x142af11c0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiKeyBasedInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiKeyBasedInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiKeyBasedInterpolator = result;
}

// @f4 0x142af11e0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiKeyBasedInterpolator;

void init_ISQRT_FACTOR_NiKeyBasedInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiKeyBasedInterpolator = result;
}
