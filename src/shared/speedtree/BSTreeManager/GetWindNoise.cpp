#define NDEBUG
#include "f4_common.h"
#include "Setting.h"
#include <DirectXMath.h>

using namespace DirectX;

extern "C" const float real_40490fdb;  // Pi

enum etWindType
{
    WIND_TYPE_PERIODIC = 0,
    WIND_TYPE_SMOOTH = 1,
    WIND_TYPE_TURBULENT = 2,
    WIND_TYPE_TURBULENT2 = 3
};

extern "C" __m128 PeriodicC;  // PeriodicC
extern "C" __m128 SmoothC;  // SmoothC
extern "C" const __m128 SmoothBC;  // SmoothBC
extern SettingT<INISettingCollection> fFlutterTurbulentC0;
extern SettingT<INISettingCollection> fFlutterTurbulentC1;
extern SettingT<INISettingCollection> fFlutterTurbulentC2;
extern SettingT<INISettingCollection> fFlutterTurbulentC3;
extern SettingT<INISettingCollection> fFlutterTurbulentSinC0;
extern SettingT<INISettingCollection> fFlutterTurbulentSinC1;
extern SettingT<INISettingCollection> fFlutterTurbulentSinC2;
extern SettingT<INISettingCollection> fFlutterTurbulentSinC3;

// src: PC_PDB_2019 0x1406962f0
float GetWindNoise(float afTime, etWindType aeWindType)
{
    XMVECTOR TurbulentC = { fFlutterTurbulentC0.Float() * real_40490fdb,
        fFlutterTurbulentC1.Float() * real_40490fdb, fFlutterTurbulentC2.Float() * real_40490fdb,
        fFlutterTurbulentC3.Float() * real_40490fdb };
    XMVECTOR TurbulentSinC = { fFlutterTurbulentSinC0.Float() * real_40490fdb,
        fFlutterTurbulentSinC1.Float(), fFlutterTurbulentSinC2.Float(), fFlutterTurbulentSinC3.Float() };
    const XMVECTOR time = XMLoadFloat(&afTime);
    XMVECTOR noise;

    switch (aeWindType)
    {
    case WIND_TYPE_PERIODIC:
    {
        XMVECTOR sine, cosine;
        XMVectorSinCosEst(&sine, &cosine, XMVectorSplatX(time) * PeriodicC);
        noise = XMVectorSplatZ(PeriodicC) * sine + XMVectorSplatY(cosine);
        break;
    }
    case WIND_TYPE_SMOOTH:
    {
        XMVECTOR sine, cosine;
        XMVectorSinCosEst(&sine, &cosine, XMVectorSplatX(time) * SmoothC);
        XMVECTOR harmonics = XMVectorSplatZ(cosine) * cosine;
        noise = XMVectorSplatY(harmonics) * (cosine * cosine) + XMVectorSplatW(sine * SmoothBC);
        break;
    }
    case WIND_TYPE_TURBULENT:
    {
        XMVECTOR timeVector = XMVectorSplatX(time);
        const XMVECTOR cosinePhase = timeVector * TurbulentC;
        timeVector *= TurbulentSinC;
        const XMVECTOR cosine = XMVectorCosEst(cosinePhase);
        const XMVECTOR sine = XMVectorSinEst(timeVector);
        const XMVECTOR harmonics = (XMVectorSplatW(cosine) * XMVectorSplatZ(cosine)) * (XMVectorSplatY(cosine) * cosine);
        const XMVECTOR flutter = sine * XMVectorSplatY(TurbulentSinC);
        noise = flutter + harmonics;
        break;
    }
    case WIND_TYPE_TURBULENT2:
    {
        XMVECTOR sine = XMVectorSinEst(XMVectorSplatX(time) * TurbulentC) * XMVectorSplatW(TurbulentSinC);
        noise = (XMVectorSplatW(sine) + XMVectorSplatZ(sine)) + (XMVectorSplatY(sine) + sine);
        break;
    }
    default:
        noise = XMVectorSplatW(PeriodicC);
        break;
    }
    XMStoreFloat(&afTime, noise);
    return afTime;
}
