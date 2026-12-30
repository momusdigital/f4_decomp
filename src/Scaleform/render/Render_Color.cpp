// Functions of Scaleform/render/Render_Color in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>

// @f4 0x142365b10  Scaleform/render/Render_Color.cpp:48
extern double real_3fe0000000000000;

uint8_t * Scaleform_Render_Color_Blend(uint8_t *argument1,uint8_t *argument2,uint8_t *argument3,float argument4)

{

  double value1;

  value1 = real_3fe0000000000000;

  argument1[2] = (char)(int64_t)

                     ((double)(((float)argument3[2] - (float)argument2[2]) * argument4 + (float)argument2[2]

                              ) + real_3fe0000000000000);

  argument1[1] = (char)(int64_t)

                     ((double)(((float)argument3[1] - (float)argument2[1]) * argument4 + (float)argument2[1]

                              ) + value1);

  *argument1 = (char)(int64_t)

                   ((double)(((float)*argument3 - (float)*argument2) * argument4 + (float)*argument2) +

                   value1);

  argument1[3] = (char)(int64_t)

                     ((double)(((float)argument3[3] - (float)argument2[3]) * argument4 + (float)argument2[3]

                              ) + value1);

  return argument1;

}

// @f4 0x142365bf0  Scaleform/render/Render_Color.cpp:620
void Scaleform_Render_Color_ConvertHSIToRGB(double hue, double saturation, double intensity, double &red,
                   double &green, double &blue) {
  double r, g, b;
  if (hue == 0.0) {
    r = g = b = intensity;
  } else if (hue > 0.0 && hue < 2.0943951023931957) {
    double slope = tan(hue - 1.0471975511965979) * (1.0 / sqrt(3.0));
    double upper = 1.5 * slope + 1.5;
    b = intensity * (1.0 - saturation);
    double lower = 1.5 * slope + 0.5;
    g = intensity * upper - b * lower;
    r = 3.0 * intensity - g - b;
  } else if (hue >= 2.0943951023931957 && hue < 4.188790204786391) {
    double slope = tan(hue - 3.141592653589793) * (1.0 / sqrt(3.0));
    double upper = 1.5 * slope + 1.5;
    r = intensity * (1.0 - saturation);
    double lower = 1.5 * slope + 0.5;
    b = intensity * upper - r * lower;
    g = 3.0 * intensity - b - r;
  } else {
    double slope = tan(hue - 5.235987755982989) * (1.0 / sqrt(3.0));
    double upper = 1.5 * slope + 1.5;
    g = intensity * (1.0 - saturation);
    double lower = 1.5 * slope + 0.5;
    r = intensity * upper - g * lower;
    b = 3.0 * intensity - r - g;
  }
  red = r;
  green = g;
  blue = b;
}

// @f4 0x142365e10  Scaleform/render/Render_Color.cpp:598
namespace ns_Scaleform_Render_Color_ConvertRGBToHSI {
// src: PC_PDB_2019 0x142365e10 (function name, class name)
// src: PDB 1.10.155 (parameter names, layout)
namespace Scaleform
{
    namespace Alg
    {
        // the library declares its min helper forced inline
        template <typename T>
        __forceinline const T Min(const T a, const T b)
        {
            return (a < b) ? a : b;
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (size 0x4; its union of channels and raw word is unused here, so an offset gap)
        class Color
        {
        public:
            static void ConvertRGBToHSI(double r, double g, double b, double* ph, double* ps, double* pi);

            uint8_t unknown000[0x4];
        };

        // intensity is the channels' mean, saturation how far the smallest channel falls below it, and the hue the
        // angle of the colour around the grey axis (zero for a grey)
        void Color::ConvertRGBToHSI(double r, double g, double b, double* ph, double* ps, double* pi)
        {
            double intensity = (r + g + b) / 3.0;
            double saturation = (intensity == 0.0) ? 1.0 : 1.0 - Alg::Min(Alg::Min(r, g), b) / intensity;
            double hue;

            if (r == g && g == b)
            {
                hue = 0.0;
            }
            else
            {
                double angle = acos(0.5 * (r - g + r - b) / sqrt((r - g) * (r - g) + (r - b) * (g - b)));
                // the library's constant here is 2/pi, used for the lower half
                hue = (g > b) ? angle : 0.63661977236758134308 - angle;
            }

            *ph = hue;
            *ps = saturation;
            *pi = intensity;
        }
    }
}
}   // namespace ns_Scaleform_Render_Color_ConvertRGBToHSI

// @f4 0x142365f40  Scaleform/render/Render_Color.cpp:507
struct Local20;
struct Local18;
struct Local10;
struct Arg1;
struct Arg2;
struct Arg3;

struct Local20
{
	float f0;
	char pad04[0x4];
};

struct Local18
{
	float f0;
	char pad04[0x4];
};

struct Local10
{
	float f0;
	char pad04[0x4];
};

struct Arg1
{
	unsigned int u0;
};

struct Arg2
{
	unsigned int u0;
};

struct Arg3
{
	unsigned int u0;
};

void Scaleform_Render_Color_GetHSI_float(unsigned __int64, void*, void*, void*);

void Scaleform_Render_Color_GetHSI_int(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3)
{
	Local10 kLocal10;
	Local18 kLocal18;
	Local20 kLocal20;
	Scaleform_Render_Color_GetHSI_float(auiArg0, &kLocal10, &kLocal18, &kLocal20);
	unsigned int v0 = (int)(kLocal10.f0 * 360.0f);
	float v1 = kLocal20.f0 * 255.0f;
	float v2 = kLocal18.f0 * 255.0f;
	apArg1->u0 = v0;
	apArg2->u0 = (int)v2;
	apArg3->u0 = (int)v1;
}

// @f4 0x142365fb0  Scaleform/render/Render_Color.cpp:550
namespace ns_Scaleform_Render_Color_GetHSI_float {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Color.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142365fb0

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline void            GetRGBFloat  (float *pr, float *pg, float *pb) const;
    inline UByte           GetRed  () const        { return Channels.Red;  }
    inline UByte           GetGreen() const        { return Channels.Green; }
    inline UByte           GetBlue () const        { return Channels.Blue; }
     void            GetHSI(float *ph, float *ps, float *pi) const;
     static void __stdcall    ConvertRGBToHSI(Double r, Double g, Double b,
                                                        Double *ph, Double *ps, Double *pi);
};
inline void        Color::GetRGBFloat(float *pr, float *pg, float *pb) const
{
    *pr = GetRed()==0   ? 0 : GetRed()   / float(255);
    *pg = GetGreen()==0 ? 0 : GetGreen() / float(255);
    *pb = GetBlue()==0  ? 0 : GetBlue()  / float(255);
}
}}
namespace Scaleform { namespace Render {
void    Color::GetHSI(float *ph, float *ps, float *pi) const
{
    float tR, tG, tB;
    GetRGBFloat(&tR, &tG, &tB);
    Double nh, ns, ni;
    ConvertRGBToHSI(tR, tG, tB, &nh, &ns, &ni);
    *ph = (float)nh;
    *ps = (float)ns;
    *pi = (float)ni;
}
// @f4-second-body 0x142365e10
void    Color::ConvertRGBToHSI(Double r, Double g, Double b,
                               Double *ph, Double *ps, Double *pi)
 {
    Double i = (r+g+b) / (Double)3.0;
    Double s = (Double) ((i == 0.0) ? 1.0 : 1.0 - (Alg::Min(Alg::Min(r,g),b) / i));
    Double h;
    if (r == g && g == b)
        h = 0.0;
    else
    {
        Double t = (Double)acos((0.5*(r-g+r-b)) / (Double)sqrt((r-g)*(r-g)+(r-b)*(g-b)));
        h = (g > b) ? t : (double(0.63661977236758134308)) - t;
    }
    *ph = h;
    *ps = s;
    *pi = i;
}
}}
}   // namespace ns_Scaleform_Render_Color_GetHSI_float

// @f4 0x142366160  Scaleform/render/Render_Color.cpp:335
namespace ns_Scaleform_Render_Color_GetHSV_int {
// src: PC_PDB_2019 0x142366160 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, the local enum, helpers)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members, channel accessors, GetRGB)
        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            unsigned char GetRed() const { return Channels.Red; }
            unsigned char GetGreen() const { return Channels.Green; }
            unsigned char GetBlue() const { return Channels.Blue; }

            void GetRGB(unsigned char* red, unsigned char* green, unsigned char* blue) const
            {
                *red = GetRed();
                *green = GetGreen();
                *blue = GetBlue();
            }

            void GetHSV(int* ph, int* ps, int* pv) const;

            Rgb32 Channels;
        };

        void Color::GetHSV(int* ph, int* ps, int* pv) const
        {
            unsigned char red;
            unsigned char green;
            unsigned char blue;
            GetRGB(&red, &green, &blue);
            int r = red;
            int g = green;
            int b = blue;

            // Which channel is the brightest decides the sector of the hue.
            enum ColorType
            {
                CT_Red,
                CT_Green,
                CT_Blue
            };
            unsigned int largest = r;
            ColorType largestType = CT_Red;
            if (static_cast<unsigned int>(g) > largest)
            {
                largest = g;
                largestType = CT_Green;
            }
            if (static_cast<unsigned int>(b) > largest)
            {
                largest = b;
                largestType = CT_Blue;
            }

            unsigned int smallest = r;
            if (static_cast<unsigned int>(g) < smallest)
            {
                smallest = g;
            }
            if (static_cast<unsigned int>(b) < smallest)
            {
                smallest = b;
            }

            int range = largest - smallest;

            *pv = largest;
            *ps = largest ? (510 * range + largest) / (2 * largest) : 0;

            if (*ps == 0)
            {
                *ph = 0;
            }
            else
            {
                switch (largestType)
                {
                case CT_Red:
                    if (g >= b)
                    {
                        *ph = (120 * (g - b) + range) / (2 * range);
                    }
                    else
                    {
                        *ph = (120 * (g - b + range) + range) / (2 * range) + 300;
                    }
                    break;
                case CT_Green:
                    if (b > r)
                    {
                        *ph = 120 + (120 * (b - r) + range) / (2 * range);
                    }
                    else
                    {
                        *ph = 60 + (120 * (b - r + range) + range) / (2 * range);
                    }
                    break;
                case CT_Blue:
                    if (r > g)
                    {
                        *ph = 240 + (120 * (r - g) + range) / (2 * range);
                    }
                    else
                    {
                        *ph = 180 + (120 * (r - g + range) + range) / (2 * range);
                    }
                    break;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Color_GetHSV_int

// @f4 0x1423662b0  Scaleform/render/Render_Color.cpp:452
namespace ns_Scaleform_Render_Color_GetHSV_float {
// src: PC_PDB_2019 0x1423662b0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Min)
        template <class T>
        inline T Min(T a, T b)
        {
            return (a < b) ? a : b;
        }

        // src: PDB 1.10.155 (Max)
        template <class T>
        inline T Max(T a, T b)
        {
            return (a > b) ? a : b;
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (members, GetRed, GetGreen, GetBlue, GetRGBFloat, GetHSV)
        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            unsigned char GetRed() const { return Channels.Red; }
            unsigned char GetGreen() const { return Channels.Green; }
            unsigned char GetBlue() const { return Channels.Blue; }

            // each channel scaled to 0..1
            void GetRGBFloat(float* pr, float* pg, float* pb) const
            {
                *pr = GetRed() == 0 ? 0 : GetRed() / 255.0f;
                *pg = GetGreen() == 0 ? 0 : GetGreen() / 255.0f;
                *pb = GetBlue() == 0 ? 0 : GetBlue() / 255.0f;
            }

            void GetHSV(float* ph, float* ps, float* pv) const;

            union
            {
                Rgb32 Channels;
                uint8_t unknown000[0x4];
            };
        };

        // hue, saturation and value, each in 0..1
        void Color::GetHSV(float* ph, float* ps, float* pv) const
        {
            float red, green, blue;
            GetRGBFloat(&red, &green, &blue);

            float lowest = Alg::Min(red, Alg::Min(green, blue));
            float highest = Alg::Max(red, Alg::Max(green, blue));
            float range = highest - lowest;

            *pv = highest;
            if (highest == 0)
            {
                // black: no saturation, no hue
                *ps = 0.0f;
                *ph = 0.0f;
                return;
            }
            *ps = range / highest;

            if (*ps == 0.0f)
            {
                *ph = 0.0f;
                return;
            }

            if (red == highest)
            {
                *ph = (green - blue) / range;
            }
            else if (green == highest)
            {
                *ph = 2 + (blue - red) / range;
            }
            else
            {
                *ph = 4 + (red - green) / range;
            }

            // sixths of the circle to a 0..1 turn
            *ph /= 6.0;
            if (*ph < 0.0)
            {
                *ph += 1.0;
            }
            if (*ph > 1.0)
            {
                *ph -= 1.0;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_Color_GetHSV_float

// @f4 0x142366480  Scaleform/render/Render_Color.cpp:516
namespace ns_Scaleform_Render_Color_SetHSI {
    struct Color { uint8_t b, g, r;
    void SetHSI(float h, float s, float v);
};
void Scaleform_Render_Color_ConvertHSIToRGB(double a, double b, double c, double* o1, double* o2, double* o3);
void Color::SetHSI(float h, float s, float i)
{
    double tR, tG, tB;
    Scaleform_Render_Color_ConvertHSIToRGB(h, s, i, &tR, &tG, &tB);
    this->r = (uint8_t)((float)tR * 255.0f);
    this->g = (uint8_t)((float)tG * 255.0f);
    this->b = (uint8_t)((float)tB * 255.0f);
}
}   // namespace ns_Scaleform_Render_Color_SetHSI

// @f4 0x142366520  Scaleform/render/Render_Color.cpp:198
namespace ns_Scaleform_Render_Color_SetHSV_int {
// src: PC_PDB_2019 0x142366520 (function name, class name)
// src: PDB 1.10.155 (members, parameter and helper names, layouts)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (Rgb32, Channels, SetRed, SetGreen, SetBlue, SetRGB, SetHSV)
        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            void SetRed(unsigned char r) { Channels.Red = r; }
            void SetGreen(unsigned char g) { Channels.Green = g; }
            void SetBlue(unsigned char b) { Channels.Blue = b; }

            void SetRGB(unsigned char r, unsigned char g, unsigned char b)
            {
                SetRed(r);
                SetGreen(g);
                SetBlue(b);
            }

            void SetHSV(int h, int s, int v);

            // the PDB's union: the channels used here, and a gap at the union's size with the raw word's alignment
            union
            {
                Rgb32 Channels;
                uint32_t unknown000[0x1];
            };
        };

        // hue in degrees, saturation and value 0..255; a grey (no saturation, or a negative hue) keeps all three
        // channels at the value. Otherwise the hue's sixth picks which channel is the value, which the floor and
        // which the rising or falling ramp, all rounded to the nearest step.
        void Color::SetHSV(int h, int s, int v)
        {
            int red = v;
            int green = v;
            int blue = v;

            if (s != 0 && h > -1)
            {
                if (h >= 360)
                {
                    h %= 360;
                }
                unsigned int within = h % 60;
                h /= 60;

                unsigned int low = (unsigned int)(2 * v * (255 - s) + 255) / 510;
                if (h & 1)
                {
                    unsigned int falling = (unsigned int)(2 * v * (15300 - s * within) + 15300) / 30600;
                    switch (h)
                    {
                    case 1:
                        red = (int)falling;
                        green = v;
                        blue = (int)low;
                        break;
                    case 3:
                        red = (int)low;
                        green = (int)falling;
                        blue = v;
                        break;
                    case 5:
                        red = v;
                        green = (int)low;
                        blue = (int)falling;
                        break;
                    }
                }
                else
                {
                    unsigned int rising = (unsigned int)(2 * v * (15300 - s * (60 - within)) + 15300) / 30600;
                    switch (h)
                    {
                    case 0:
                        red = v;
                        green = (int)rising;
                        blue = (int)low;
                        break;
                    case 2:
                        red = (int)low;
                        green = v;
                        blue = (int)rising;
                        break;
                    case 4:
                        red = (int)rising;
                        green = (int)low;
                        blue = v;
                        break;
                    }
                }
            }

            SetRGB((unsigned char)red, (unsigned char)green, (unsigned char)blue);
        }
    }
}
}   // namespace ns_Scaleform_Render_Color_SetHSV_int

// @f4 0x142366670  Scaleform/render/Render_Color.cpp:273
namespace ns_Scaleform_Render_Color_SetHSV_float {
namespace Scaleform {
namespace Render {

class Color
{
public:
    struct Rgb32
    {
        unsigned char Blue;
        unsigned char Green;
        unsigned char Red;
        unsigned char Alpha;
    };

    union
    {
        Rgb32 Channels;
        unsigned long Raw;
    };

    inline void SetRGBFloat(float r, float g, float b)
    {
        Channels.Red = (unsigned char)(r * 255);
        Channels.Green = (unsigned char)(g * 255);
        Channels.Blue = (unsigned char)(b * 255);
    }

    // src: PC_PDB_2019 0x142366670
    void SetHSV(float h, float s, float v);
};

void Color::SetHSV(float h, float s, float v)
{
    float r, g, b;
    float f, p, q, t;

    if (s == 0)
    {
        // achromatic (gray)
        r = g = b = v;
        goto convert_rgb;
    }
    // sector 0 to 5
    if (h == 1.0)
        h = 0.0;
    else
        h *= 6.0;
    // factorial part of hue
    f = h - (int)h;
    p = v * (1.0f - s);
    q = v * (1.0f - s * f);
    t = v * (1.0f - s * (1.0f - f));
    switch ((int)h)
    {
    case 0:
        r = v;
        g = t;
        b = p;
        break;
    case 1:
        r = q;
        g = v;
        b = p;
        break;
    case 2:
        r = p;
        g = v;
        b = t;
        break;
    case 3:
        r = p;
        g = q;
        b = v;
        break;
    case 4:
        r = t;
        g = p;
        b = v;
        break;
    default:
        r = v;
        g = p;
        b = q;
        break;
    }
convert_rgb:
    SetRGBFloat(r, g, b);
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Color_SetHSV_float
