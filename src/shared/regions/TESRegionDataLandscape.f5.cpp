// Functions of shared/regions/TESRegionDataLandscape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "TESForm.h"

// @f4 0x14028d140  shared/regions/TESRegionDataLandscape.cpp:145
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void*, bool);
protected:
    static void UpdateInitState(char*, unsigned*);
};

template<class T, int N> class DynamicMemoryManagementPol {};
template<class T, int N, template<class, int> class Policy>
class BSStringT : public Policy<T, N> {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() {
        T* buffer = pString;
        if (buffer) {
            MemoryManager::GetSingleton().Deallocate(buffer, false);
            pString = 0;
        }
    }
private:
    T* pString;
    unsigned short sLen, sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

enum REGION_DATA_ID { kLandscape = 5 };

class TESRegionData {
public:
    virtual ~TESRegionData();
    // Unidentified base virtuals in vtable order.
    virtual void UnknownVirtual08();
    virtual void InitItem(TESForm*);
    virtual REGION_DATA_ID GetDataType() const = 0; // name inferred
    virtual void UnknownVirtual20() = 0;
    virtual void UnknownVirtual28() = 0;
    virtual void BlendInto(const TESRegionData*, unsigned) = 0;
    virtual void UnknownVirtual38() = 0;

    bool SetPriority(unsigned char);
    bool bOverride;
    bool bIgnore;
    unsigned char cPriority;
};

class TESRegionDataLandscape : public TESRegionData {
public:
    virtual void BlendInto(const TESRegionData* apRegionData, unsigned aiTotalBlending);
    virtual void UnknownVirtual40();
    // Names inferred from texture path access.
    virtual bool GetCanopyShadowTexture(BSString&) const;
    virtual bool SetCanopyShadowTexture(const BSString&);
};

// src: PC_PDB_2019 0x14028d140
void TESRegionDataLandscape::BlendInto(const TESRegionData* apRegionData, unsigned aiTotalBlending) {
    if (!apRegionData)
        return;

    BSString strtemp;
    if (apRegionData->GetDataType() != kLandscape || !aiTotalBlending)
        return;

    const TESRegionDataLandscape* landscape = static_cast<const TESRegionDataLandscape*>(apRegionData);
    if (bIgnore) {
        bOverride = landscape->bOverride;
        SetPriority(landscape->cPriority);
        landscape->GetCanopyShadowTexture(strtemp);
        SetCanopyShadowTexture(strtemp);
    } else if (!landscape->bIgnore) {
        if (bOverride) {
            if (landscape->bOverride && landscape->cPriority > cPriority) {
                bOverride = landscape->bOverride;
                SetPriority(landscape->cPriority);
                landscape->GetCanopyShadowTexture(strtemp);
                SetCanopyShadowTexture(strtemp);
                return;
            }
        } else if (landscape->bOverride) {
            bOverride = landscape->bOverride;
            SetPriority(landscape->cPriority);
            landscape->GetCanopyShadowTexture(strtemp);
            SetCanopyShadowTexture(strtemp);
        } else {
            if (landscape->cPriority > cPriority) {
                landscape->GetCanopyShadowTexture(strtemp);
                SetCanopyShadowTexture(strtemp);
            }

            int current = cPriority;
            int incoming = landscape->cPriority;
            float currentWeight = float(current * current) + (100 - current) * incoming;
            float incomingWeight = float((100 - incoming) * current + incoming * incoming);
            SetPriority(static_cast<unsigned char>(floorf((currentWeight + incomingWeight) * 0.005f)));
        }
    }
}
