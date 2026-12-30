// src: PC_PDB_2019 0x140795290
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"


template <uint32_t uiBits, uint32_t uiAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    uint32_t uiHandle;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public HandleT
{
public:
    BSPointerHandle() {}
};



template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObj);
};

// TESForm::GetFormByNumericID (absent from shared TESForm.h)
extern TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;
extern float fFlightLandingSearchRadiusBaseDefault_uValue_str;

static inline BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateRefHandleSafe(TESObjectREFR* apRef)
{
    if (apRef && (apRef->BSHandleRefObject::GetRefCount() & 0x3FF) == 0)
    {
        return BSUntypedPointerHandle_21_5_hNull;
    }
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);                  // slot 1 (+0x08)
    virtual void vslot02();
    virtual void vslot03();
    virtual bool ReadInt(int& arValue);                      // slot 4 (+0x20)
    virtual void vslot05();
    virtual bool ReadUShort(unsigned short& arValue);        // slot 6 (+0x30)
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual bool ReadBool(bool& arValue);                    // slot 10 (+0x50)
    virtual void vslot11();
    virtual bool ReadUInt(unsigned int& arValue);            // slot 12 (+0x60)
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual unsigned int GetStreamVersion() const;           // slot 19 (+0x98)

    bool ReadPoint3(NiPoint3& arPoint)
    {
        ReadFloat(arPoint.x);
        ReadFloat(arPoint.y);
        return ReadFloat(arPoint.z);
    }
};

class PathingRequestFly
{
public:
    virtual ~PathingRequestFly();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void Read(BSPathingStreamRead& arStream);        // slot 4 (+0x20)

    uint64_t m_baseStorage[(352 - 8) / 8];
};

enum LANDING_TYPE
{
};

class PathingRequestFlyLand : public PathingRequestFly
{
public:
    virtual void Read(BSPathingStreamRead& arStream);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLandingRef;  // +0x160
    NiPoint3 GroundLocation;                                                      // +0x164
    LANDING_TYPE eLandingType;                                                    // +0x170
    float SearchRadius;                                                           // +0x174
    float SphereRadius;                                                           // +0x178
    unsigned short MaxSearchAttempts;                                             // +0x17c
    bool bSearchOverrideGoalAngle;                                                // +0x17e
};

void PathingRequestFlyLand::Read(BSPathingStreamRead& arStream)
{
    PathingRequestFly::Read(arStream);

    arStream.ReadPoint3(GroundLocation);

    {
        int iLandingType;
        arStream.ReadInt(iLandingType);
        eLandingType = static_cast<LANDING_TYPE>(iLandingType);
    }

    arStream.ReadFloat(SearchRadius);

    if (arStream.GetStreamVersion() >= 0x38)
    {
        arStream.ReadFloat(SphereRadius);
        arStream.ReadUShort(MaxSearchAttempts);
    }
    else
    {
        SphereRadius = fFlightLandingSearchRadiusBaseDefault_uValue_str;
        MaxSearchAttempts = 1;
    }

    arStream.ReadBool(bSearchOverrideGoalAngle);

    unsigned int iformID = 0;
    arStream.ReadUInt(iformID);
    TESObjectREFR* pRef = 0;
    const TESForm* pForm = TESForm_GetFormByNumericID(iformID);
    if (pForm)
    {
        pRef = const_cast<TESForm*>(pForm)->IsReference();
    }
    hLandingRef = CreateRefHandleSafe(pRef);
}
