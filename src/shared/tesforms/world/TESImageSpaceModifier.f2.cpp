// Functions of shared/tesforms/world/TESImageSpaceModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14039a430  shared/tesforms/world/TESImageSpaceModifier.cpp:513
struct Color { float r, g, b, a;  };
struct Tint { float amount, r, g, b; };
struct Point { float x, y; };
struct ImageParameters {
    float hdr[9], cinema[3];
    Tint tint;
    float depthOfField[6];
};
void ImageSpaceBaseData_ctor(ImageParameters*);
struct ImageLayer : ImageParameters {
    ImageLayer() { ImageSpaceBaseData_ctor(this); }
};
struct NiFloatInterpolator;
struct TrackMethods {
    void* base[41];
    bool (*ColorAt)(NiFloatInterpolator*, float, void*, Color*);
    void* other[2];
    bool (*FloatAt)(NiFloatInterpolator*, float, void*, float*);
};
struct NiFloatInterpolator {
    TrackMethods* methods;
    static void Sample(NiFloatInterpolator* track, float time, float& value) {
        if (track) track->methods->FloatAt(track, time, 0, &value);
        else value = 0.0f;
    }
};
struct Projection { float position[3], scale; };
struct NiAVObject;
struct CameraMethods { void* base[51]; void (*Update)(NiAVObject*); };
struct NiAVObject { CameraMethods* methods; char state[0x98]; Projection view, projection; };
struct TESImageSpaceModifier {
    char form[0x20]; bool animated; float duration;
    char trackInfo[0xc0]; bool useTarget; Point center; char settings[0xc]; bool useFocusTarget; unsigned char flags;
    char data[0x1e];
    NiFloatInterpolator* hdr[9][2]; NiFloatInterpolator* unusedHdr[16]; NiFloatInterpolator* cinema[3][2]; NiFloatInterpolator* unusedCinema[2];
    NiFloatInterpolator *blur, *doubleVision, *tint, *fade, *radialStrength, *rampUp, *startRadius, *rampDown, *downStart;
    NiFloatInterpolator *focusStrength, *focusX, *focusY, *focusDistance, *focusRange, *focusRadius;
    void Apply(float elapsed, float weight, NiAVObject* camera);
};
struct Effects {
    Tint fade; float blur, doubleVision, radialStrength, rampUp, startRadius, rampDown, downStart;
    Point center; float focusStrength; Point focus; float focusDistance, focusRange, flags, focusRadius;
};
extern const float TESImageSpaceModifier_fOpDefault[2];
extern float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern void* ImageSpaceManager_pInstance;
bool PlayerCamera_QCameraEquals(void*, unsigned);
void ImageSpaceManager_GetRadialBlurCenterFromWorldBound(Projection*, Point*);
void ImageSpaceManager_GetDepthOfFieldParamsFromPoint(Projection*, Point*);
void ImageSpaceManager_GetDepthOfFieldParamsFromWorldBound(Projection*, Point*);
void ImageSpaceManager_ApplyModifier(void*, ImageParameters*, ImageParameters*, Effects*, float);

inline void SampleTint(NiFloatInterpolator* track, float time, float weight, Color& color, Tint& tint) {
    if (track) track->methods->ColorAt(track, time, 0, &color);
    else {
        color.r = 1.0f;
        color.g = 1.0f;
        color.b = 1.0f;
        color.a = 0.0f;
    }
    color.a *= weight;
    if (color.a > 1.0f) color.a = 1.0f;
    else if (color.a < 0.0f) color.a = 0.0f;
    tint.amount = color.a;
    tint.r = color.r;
    tint.g = color.g;
    tint.b = color.b;
}

// Samples the two image-space modifier layers and applies their weighted camera effects.
// src: reasoned from the HDR, tint, radial blur and focus tracks
void TESImageSpaceModifier::Apply(float afAge, float weight, NiAVObject* apTarget) {
    if (animated) {
        afAge /= duration;
        if (afAge > 1.0f) afAge = 1.0f;
        else if (afAge < 0.0f) afAge = 0.0f;
    } else afAge = 0.0f;
    ImageLayer kbaseData[2];
    for (int i = 0; i < 9; ++i) {
        for (int layer = 0; layer < 2; ++layer) {
            NiFloatInterpolator* track = hdr[i][layer];
            if (track) track->methods->FloatAt(track, afAge, 0, &kbaseData[layer].hdr[i]);
            else kbaseData[layer].hdr[i] = TESImageSpaceModifier_fOpDefault[layer];
        }
    }
    for (int i = 0; i < 3; ++i) {
        for (int layer = 0; layer < 2; ++layer) {
            NiFloatInterpolator* track = cinema[i][layer];
            if (track) track->methods->FloatAt(track, afAge, 0, &kbaseData[layer].cinema[i]);
            else kbaseData[layer].cinema[i] = TESImageSpaceModifier_fOpDefault[layer];
        }
    }
    Color colval = {0.0f, 0.0f, 0.0f, 0.0f};
    Effects kmodData;
    SampleTint(tint, afAge, weight, colval, kbaseData[0].tint);
    SampleTint(fade, afAge, weight, colval, kmodData.fade);
    float blur, fdoubleval, fradialblurstr, fradialblurrampup, fradialblurstart, fradialblurrampdown, fradialblurdownstart;
    float fdofstrength, fdofdistance, fdofrange, fdofvignetteradius, fdofvignettestrength, fmbstr;
    NiFloatInterpolator::Sample(this->blur, afAge, blur);
    NiFloatInterpolator::Sample(this->doubleVision, afAge, fdoubleval);
    NiFloatInterpolator::Sample(this->radialStrength, afAge, fradialblurstr);
    NiFloatInterpolator::Sample(this->rampUp, afAge, fradialblurrampup);
    NiFloatInterpolator::Sample(this->startRadius, afAge, fradialblurstart);
    NiFloatInterpolator::Sample(this->rampDown, afAge, fradialblurrampdown);
    NiFloatInterpolator::Sample(this->downStart, afAge, fradialblurdownstart);
    NiFloatInterpolator::Sample(this->focusStrength, afAge, fdofstrength);
    NiFloatInterpolator::Sample(this->focusX, afAge, fdofdistance);
    NiFloatInterpolator::Sample(this->focusY, afAge, fdofrange);
    NiFloatInterpolator::Sample(this->focusDistance, afAge, fdofvignetteradius);
    NiFloatInterpolator::Sample(this->focusRange, afAge, fdofvignettestrength);
    NiFloatInterpolator::Sample(this->focusRadius, afAge, fmbstr);
    blur *= weight;
    if (blur > 7.0f) blur = 7.0f;
    else if (blur < 0.0f) blur = 0.0f;
    kmodData.blur = blur;
    kmodData.doubleVision = fdoubleval * weight;
    Point kcenter = this->center;
    if (useTarget && apTarget) {
        apTarget->methods->Update(apTarget);
        ImageSpaceManager_GetRadialBlurCenterFromWorldBound(&apTarget->projection, &kcenter);
    } else if (useTarget) {
        Point middle = {0.5f, 0.5f};
        kcenter = middle;
    }
    kmodData.radialStrength = fradialblurstr * weight;
    kmodData.rampUp = fradialblurrampup;
    kmodData.startRadius = fradialblurstart;
    kmodData.rampDown = fradialblurrampdown;
    kmodData.downStart = fradialblurdownstart;
    kmodData.center.x = kcenter.x;
    kmodData.center.y = kcenter.y;
    Point focus = {fdofdistance, fdofrange};
    kcenter = focus;
    if (useFocusTarget && apTarget) {
        apTarget->methods->Update(apTarget);
        Projection& p = apTarget->projection;
        if ((p.position[0] != NiPoint3_ZERO || p.position[1] != NiPoint3_ZERO_y || p.position[2] != NiPoint3_ZERO_z)
            && p.scale != 0.0f && !PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12)) ImageSpaceManager_GetDepthOfFieldParamsFromWorldBound(&p, &kcenter);
        else ImageSpaceManager_GetDepthOfFieldParamsFromPoint(&apTarget->view, &kcenter);
    } else if (useFocusTarget) {
        Point bottom = {0.0f, 1.0f};
        kcenter = bottom;
        fdofstrength = 0.0f;
    }
    kmodData.focusStrength = fdofstrength * weight;
    kmodData.flags = static_cast<float>(flags);
    kmodData.focus.x = kcenter.x;
    kmodData.focus.y = kcenter.y;
    kmodData.focusDistance = fdofvignetteradius;
    kmodData.focusRange = fdofvignettestrength;
    kmodData.focusRadius = fmbstr;
    ImageSpaceManager_ApplyModifier(ImageSpaceManager_pInstance, &kbaseData[0], &kbaseData[1], &kmodData, weight);
}

// @f4 0x14039be20  gamebryo/corelibs/nimain/NiColor.inl:178
extern "C" bool NiColorA_operator_eq(const float* self, const float* c)
{
    if (self[0] == c[0] &&
        self[1] == c[1] &&
        self[2] == c[2] &&
        self[3] == c[3])
    {
        return true;
    }
    return false;
}
