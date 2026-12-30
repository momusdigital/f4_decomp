#include <f4_common.h>

namespace Scaleform {
    template <typename T, int SID>
    struct AllocatorPagedLH_POD {};

    template <typename T, int N, int M, typename Allocator>
    class ArrayPagedBase {
    public:
        enum {
            PageShift = N,
            PageSize = 1 << PageShift,
            PageMask = PageSize - 1
        };

        void* pHeap;
        size_t Size;
        size_t NumPages;
        size_t MaxPages;
        T** Pages;

    private:
        void allocatePage(size_t nb);

    public:
        __forceinline void PushBack(const T& val) {
            size_t nb = Size >> PageShift;
            if (nb >= NumPages) {
                allocatePage(nb);
            }
            Pages[nb][Size & PageMask] = val;
            ++Size;
        }
    };

    template <typename T, int N, int M, int SID>
    class ArrayPagedLH_POD : public ArrayPagedBase<T, N, M, AllocatorPagedLH_POD<T, SID> > {};

    namespace GFx {
        template <typename Container>
        class PathDataEncoder {
        public:
            Container* Data;

            unsigned int WriteQuad(int cx, int cy, int ax, int ay);
        };
    }
}

// src: PC_PDB_2019 0x142427c40
template <>
unsigned int Scaleform::GFx::PathDataEncoder<Scaleform::ArrayPagedLH_POD<unsigned char, 12, 256, 261> >::WriteQuad(
    int cx, int cy, int ax, int ay) {
    int minV = cx;
    int maxV = cx;
    if (cy < minV) minV = cy;
    if (cy > maxV) maxV = cy;
    if (ax < minV) minV = ax;
    if (ax > maxV) maxV = ax;
    if (ay < minV) minV = ay;
    if (ay > maxV) maxV = ay;

    if (minV >= -16 && maxV <= 15) {
        Data->PushBack(static_cast<uint8_t>((cx << 4) | 8));
        Data->PushBack(static_cast<uint8_t>(((((cx >> 4) & 1) | (cy << 1)) & 0x3f) | (ax << 6)));
        Data->PushBack(static_cast<uint8_t>(((ax >> 2) & 7) | (ay << 3)));
        return 3;
    }

    if (minV >= -64 && maxV <= 63) {
        Data->PushBack(static_cast<uint8_t>((cx << 4) | 9));
        Data->PushBack(static_cast<uint8_t>(((cx >> 4) & 7) | (cy << 3)));
        Data->PushBack(static_cast<uint8_t>(((cy >> 5) & 3) | (ax << 2)));
        Data->PushBack(static_cast<uint8_t>(((ax >> 6) & 1) | (ay << 1)));
        return 4;
    }

    if (minV >= -256 && maxV <= 255) {
        Data->PushBack(static_cast<uint8_t>((cx << 4) | 10));
        Data->PushBack(static_cast<uint8_t>(((cx >> 4) & 0x1f) | (cy << 5)));
        Data->PushBack(static_cast<uint8_t>(((cy >> 3) & 0x3f) | (ax << 6)));
        Data->PushBack(static_cast<uint8_t>(((ax >> 2) & 0x7f) | (ay << 7)));
        Data->PushBack(static_cast<uint8_t>(ay >> 1));
        return 5;
    }

    if (minV >= -1024 && maxV <= 1023) {
        Data->PushBack(static_cast<uint8_t>((cx << 4) | 11));
        Data->PushBack(static_cast<uint8_t>(((cx >> 4) & 0x7f) | (cy << 7)));
        Data->PushBack(static_cast<uint8_t>(cy >> 1));
        Data->PushBack(static_cast<uint8_t>(((cy >> 9) & 3) | (ax << 2)));
        Data->PushBack(static_cast<uint8_t>(((ax >> 6) & 0x1f) | (ay << 5)));
        Data->PushBack(static_cast<uint8_t>(ay >> 3));
        return 6;
    }

    if (minV >= -4096 && maxV <= 4095) {
        Data->PushBack(static_cast<uint8_t>((cx << 4) | 12));
        Data->PushBack(static_cast<uint8_t>(cx >> 4));
        Data->PushBack(static_cast<uint8_t>(((cx >> 12) & 1) | (cy << 1)));
        Data->PushBack(static_cast<uint8_t>(((cy >> 7) & 0x3f) | (ax << 6)));
        Data->PushBack(static_cast<uint8_t>(ax >> 2));
        Data->PushBack(static_cast<uint8_t>(((ax >> 10) & 7) | (ay << 3)));
        Data->PushBack(static_cast<uint8_t>(ay >> 5));
        return 7;
    }

    if (minV >= -16384 && maxV <= 16383) {
        Data->PushBack(static_cast<uint8_t>((cx << 4) | 13));
        Data->PushBack(static_cast<uint8_t>(cx >> 4));
        Data->PushBack(static_cast<uint8_t>(((cx >> 12) & 7) | (cy << 3)));
        Data->PushBack(static_cast<uint8_t>(cy >> 5));
        Data->PushBack(static_cast<uint8_t>(((cy >> 13) & 3) | (ax << 2)));
        Data->PushBack(static_cast<uint8_t>(ax >> 6));
        Data->PushBack(static_cast<uint8_t>(((ax >> 14) & 1) | (ay << 1)));
        Data->PushBack(static_cast<uint8_t>(ay >> 7));
        return 8;
    }

    if (minV >= -65536 && maxV <= 65535) {
        Data->PushBack(static_cast<uint8_t>((cx << 4) | 14));
        Data->PushBack(static_cast<uint8_t>(cx >> 4));
        Data->PushBack(static_cast<uint8_t>(((cx >> 12) & 0x1f) | (cy << 5)));
        Data->PushBack(static_cast<uint8_t>(cy >> 3));
        Data->PushBack(static_cast<uint8_t>(((cy >> 11) & 0x3f) | (ax << 6)));
        Data->PushBack(static_cast<uint8_t>(ax >> 2));
        Data->PushBack(static_cast<uint8_t>(((ax >> 10) & 0x7f) | (ay << 7)));
        Data->PushBack(static_cast<uint8_t>(ay >> 1));
        Data->PushBack(static_cast<uint8_t>(ay >> 9));
        return 9;
    }

    Data->PushBack(static_cast<uint8_t>((cx << 4) | 15));
    Data->PushBack(static_cast<uint8_t>(cx >> 4));
    Data->PushBack(static_cast<uint8_t>(((cx >> 12) & 0x7f) | (cy << 7)));
    Data->PushBack(static_cast<uint8_t>(cy >> 1));
    Data->PushBack(static_cast<uint8_t>(cy >> 9));
    Data->PushBack(static_cast<uint8_t>(((cy >> 17) & 3) | (ax << 2)));
    Data->PushBack(static_cast<uint8_t>(ax >> 6));
    Data->PushBack(static_cast<uint8_t>(((ax >> 14) & 0x1f) | (ay << 5)));
    Data->PushBack(static_cast<uint8_t>(ay >> 3));
    Data->PushBack(static_cast<uint8_t>(ay >> 11));
    return 10;
}
