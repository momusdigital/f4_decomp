#include "f4_common.h"

namespace Scaleform {
namespace Render {
class GlyphFitter;
}
}
namespace Scaleform {
namespace Render {
class GlyphFitter {
public:
    enum FitDir {};
public:
    void FitGlyph(int heightInPixels, int widthInPixels, int lowerCaseTop, int upperCaseTop);
private:
    void computeBounds();
    void computeLerpRamp(::Scaleform::Render::GlyphFitter::FitDir, int, int, int, int);
    void detectEvents(::Scaleform::Render::GlyphFitter::FitDir);
    void removeDuplicateClosures();
};
}
}

// src: PC_PDB_2019 0x1424767c0
void Scaleform::Render::GlyphFitter::FitGlyph(int heightInPixels, int widthInPixels, int lowerCaseTop, int upperCaseTop)
{
    uint8_t *self = (uint8_t *)this;
    int v1;

    if (widthInPixels != 0) {
        v1 = *(int *)(self + 8) / widthInPixels;
    }
    else {
        v1 = 1;
    }
    *(int *)(self + 0x104) = v1;
    if (heightInPixels != 0) {
        v1 = *(int *)(self + 8) / heightInPixels;
    }
    else {
        v1 = 1;
    }
    *(int *)(self + 0x108) = v1;
    *(int *)(self + 0x10c) = (*(int *)(self + 8) / v1) * v1;
    if ((heightInPixels != 0) || (widthInPixels != 0)) {
        ((::Scaleform::Render::GlyphFitter *)(self))->removeDuplicateClosures();
        ((::Scaleform::Render::GlyphFitter *)(self))->computeBounds();
        if ((heightInPixels != 0) && (*(short *)(self + 0xfe) > *(short *)(self + 0xfa))) {
            ((::Scaleform::Render::GlyphFitter *)(self))->detectEvents((::Scaleform::Render::GlyphFitter::FitDir)(2));
            ((::Scaleform::Render::GlyphFitter *)(self))->computeLerpRamp((::Scaleform::Render::GlyphFitter::FitDir)(2), *(int *)(self + 0x108), ((int)*(short *)(self + 0xfe) - (int)*(short *)(self + 0xfa)) / 3 + (int)*(short *)(self + 0xfa), lowerCaseTop, upperCaseTop);
        }
        if ((widthInPixels != 0) && (*(short *)(self + 0xfe) > *(short *)(self + 0xfa))) {
            ((::Scaleform::Render::GlyphFitter *)(self))->detectEvents((::Scaleform::Render::GlyphFitter::FitDir)(1));
            ((::Scaleform::Render::GlyphFitter *)(self))->computeLerpRamp((::Scaleform::Render::GlyphFitter::FitDir)(1), *(int *)(self + 0x104), ((int)*(short *)(self + 0xfc) - (int)*(short *)(self + 0xf8)) / 3 + (int)*(short *)(self + 0xf8), 0, 0);
        }
    }
    return;
}
