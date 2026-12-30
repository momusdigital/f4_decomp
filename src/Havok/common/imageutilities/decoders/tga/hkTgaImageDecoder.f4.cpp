// Functions of Havok/common/imageutilities/decoders/tga/hkTgaImageDecoder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "types/hkIstream.h"

// @f4 0x142037d60  Havok/common/imageutilities/decoders/tga/hkTgaImageDecoder.cpp:62

class hkImage : public hkReferencedObject {
public:
    enum DataType { TYPE_UINT8 };
    enum UsageType { USAGE_COLOR_R, USAGE_COLOR_G, USAGE_COLOR_B, USAGE_COLOR_A };
    struct ChannelInfo {
        unsigned m_offset, m_pitch;
        unsigned short m_elementStride;
        hkEnum<DataType, unsigned char> m_dataType;
        hkEnum<UsageType, unsigned char> m_usage;
        __forceinline void set(int offset, int pitch, int stride, DataType type, UsageType usage) {
            m_offset = offset;
            m_pitch = pitch;
            m_elementStride = static_cast<unsigned short>(stride);
            m_dataType = type;
            m_usage = usage;
        }
    };
    struct Descriptor {
        unsigned m_imageWidth, m_imageHeight;
        hkArray<ChannelInfo> m_channelInfos;
        Descriptor();
        int getNumBitsPerPixel() const;
    };
    static hkImage* createImage(const Descriptor&);
    virtual void getDescriptor(Descriptor&) const = 0;
    virtual void* accessData() = 0;
};

namespace hkTgaDecoderImpl {
// @f4-second-body 0x142038260
void flipY(unsigned char*& data, hkImage::Descriptor& textureInfo) {
    if (data) {
        int pitch = (textureInfo.getNumBitsPerPixel() / 8) * textureInfo.m_imageWidth;
        hkArray<unsigned char> buffer(pitch);
        unsigned height = textureInfo.m_imageHeight;
        unsigned char* top = data;
        int halfHeight = height / 2;
        unsigned char* bottom = data + (height - 2) * pitch;
        for (int i = 0; i < halfHeight; ++i) {
            hkString::memCpy(buffer.begin(), bottom, pitch);
            hkString::memCpy(bottom, top, pitch);
            hkString::memCpy(top, buffer.begin(), pitch);
            bottom -= pitch;
            top += pitch;
        }
    }
}
}

struct TgaHeader {
    unsigned char idLength, colorMapType, imageType;
    unsigned char colorMapSpec[5];
    unsigned short xOrigin, yOrigin, width, height;
    unsigned char pixelDepth, descriptor;
};
class hkTgaImageDecoder {
public:
    static hkImage* load(hkIstream& stream);
};

// src: PC_PDB_2019 0x142037d60
hkImage* hkTgaImageDecoder::load(hkIstream& s) {
    if (!s.isOk()) return 0;
    TgaHeader tga;
    s.read(&tga, sizeof(tga));
    if (tga.colorMapType || (tga.imageType != 2 && tga.imageType != 10)) return 0;
    if (tga.idLength) {
        char dummy[256];
        s.read(dummy, tga.idLength);
    }

    hkImage::Descriptor imgInfo;
    imgInfo.m_imageWidth = tga.width;
    imgInfo.m_imageHeight = tga.height;
    bool hasAlpha = tga.pixelDepth == 32;
    int stride = tga.pixelDepth / 8;
    int pitch = stride * imgInfo.m_imageWidth;
    imgInfo.m_channelInfos.expandOne().set(0, pitch, stride, hkImage::TYPE_UINT8, hkImage::USAGE_COLOR_R);
    imgInfo.m_channelInfos.expandOne().set(1, pitch, stride, hkImage::TYPE_UINT8, hkImage::USAGE_COLOR_G);
    imgInfo.m_channelInfos.expandOne().set(2, pitch, stride, hkImage::TYPE_UINT8, hkImage::USAGE_COLOR_B);
    if (hasAlpha) imgInfo.m_channelInfos.expandOne().set(3, pitch, stride, hkImage::TYPE_UINT8, hkImage::USAGE_COLOR_A);

    hkImage* image = hkImage::createImage(imgInfo);
    unsigned char* data = static_cast<unsigned char*>(image->accessData());
    int offset = 0;
    unsigned char bgr[3];
    for (unsigned row = 0; row < imgInfo.m_imageHeight; ++row) {
        for (unsigned column = 0; column < imgInfo.m_imageWidth;) {
            if (tga.imageType == 10) {
                unsigned char PacketInfo;
                s.read(&PacketInfo, 1);
                unsigned short count = (PacketInfo & 127) + 1;
                if (PacketInfo & 128) {
                    s.read(bgr, 3);
                    unsigned char a = 0;
                    if (hasAlpha) s.read(&a, 1);
                    while (count--) {
                        data[offset++] = bgr[2];
                        data[offset++] = bgr[1];
                        data[offset++] = bgr[0];
                        if (hasAlpha) data[offset++] = a;
                        ++column;
                    }
                } else {
                    while (count--) {
                        s.read(bgr, 3);
                        data[offset++] = bgr[2];
                        data[offset++] = bgr[1];
                        data[offset++] = bgr[0];
                        if (hasAlpha) {
                            unsigned char a;
                            s.read(&a, 1);
                            data[offset++] = a;
                        }
                        ++column;
                    }
                }
            } else {
                s.read(bgr, 3);
                data[offset++] = bgr[2];
                data[offset++] = bgr[1];
                data[offset++] = bgr[0];
                if (hasAlpha) {
                    unsigned char a;
                    s.read(&a, 1);
                    data[offset++] = a;
                }
                ++column;
            }
        }
    }
    if (tga.descriptor & 32) hkTgaDecoderImpl::flipY(data, imgInfo);
    return image;
}
