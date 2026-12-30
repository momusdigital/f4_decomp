// Functions of Scaleform/gfx/GFx_SpriteDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1423156b0  Scaleform/gfx/GFx_SpriteDef.cpp:625
namespace ns_Scaleform_GFx_PlaceObjectTag_CheckForCxForm {
// src: PC_PDB_2019 0x1423156b0
extern __m128 xmm_0000000000000000000000003f800000; // identity row 0
extern __m128 xmm_00000000000000003f80000000000000; // identity row 1

namespace Scaleform {
namespace Render {
template <class T> class Matrix2x4
{
public:
    __m128 M0;
    __m128 M1;
    Matrix2x4() : M0(xmm_0000000000000000000000003f800000), M1(xmm_00000000000000003f80000000000000) {}
};
}
namespace GFx {

class StreamContext
{
public:
    const unsigned char* pData;
    unsigned __int64 DataSize;
    unsigned __int64 CurByteIndex;
    unsigned int CurBitIndex;

    StreamContext(const unsigned char* pdata) : pData(pdata), DataSize(~0ull), CurByteIndex(0), CurBitIndex(0) {}
    void Skip(unsigned __int64 n) { CurByteIndex += n; }
    void ReadMatrix(Render::Matrix2x4<float>* pm);
};

class GFxPlaceObjectBase
{
public:
    virtual ~GFxPlaceObjectBase();
};

class PlaceObjectTag : public GFxPlaceObjectBase
{
public:
    bool HasCxForm;
    unsigned char pData[1];
    void CheckForCxForm(unsigned __int64 dataSz);
};

void PlaceObjectTag::CheckForCxForm(unsigned __int64 dataSz)
{
    StreamContext sc(pData);
    sc.Skip(4);
    Render::Matrix2x4<float> mat;
    sc.ReadMatrix(&mat);
    HasCxForm = (sc.CurByteIndex < dataSz - 1);
}

}
}
}   // namespace ns_Scaleform_GFx_PlaceObjectTag_CheckForCxForm

// @f4 0x142318430  Scaleform/gfx/GFx_SpriteDef.cpp:850
namespace ns_Scaleform_GFx_PlaceObject2Tag_UnpackEventHandlers {
extern const __m128 xmm_0000000000000000000000003f800000;
extern const __m128 xmm_00000000000000003f80000000000000;

namespace Scaleform
{
struct ArrayDefaultPolicy;
template <class T, int Stat, class Policy>
class ArrayLH;

// src: PC_PDB_2019 0x14210ec90
class RefCountVImpl
{
public:
    void Release();
};

namespace Render
{
// src: PC_PDB_2019 0x1421ad990
class Cxform
{
public:
    Cxform();

private:
    float M[2][4];
};

// src: reasoned from the two rows of the default transform
struct Matrix2F
{
    __m128 Row0;
    __m128 Row1;
};
}

namespace GFx
{
class SwfEvent;
class DisplayObjContainer;
class TimelineSnapshot;
struct CharPosInfoFlags;

namespace ActionPriority
{
enum Priority : int;
}

// src: reasoned from the placement action selected by the tag
enum PlaceActionType : int;

typedef ArrayLH<SwfEvent*, 260, ArrayDefaultPolicy> SwfEventArray;

// src: reasoned from the cached handlers in the tag data
#pragma pack(push, 1)
struct PlaceObject2EventData
{
    enum
    {
        HasEventHandlers = 0x80
    };

    unsigned char Flags;
    SwfEventArray* EventHandlers;
};
#pragma pack(pop)

// src: PC_PDB_2019 0x142314750
class GFxPlaceObjectBase
{
public:
    struct UnpackedData
    {
        // src: reasoned from the placement attributes and their default values
        Render::Cxform ColorTransform;
        Render::Matrix2F Matrix;
        RefCountVImpl* Filters;
        float Ratio;
        unsigned Depth;
        unsigned CharacterId;
        const char* Name;
        unsigned Flags;
        unsigned char BlendMode;
        bool Visible;
        const char* ClassName;
        SwfEventArray* EventHandlers;
        uint32_t BackgroundColor;
        PlaceActionType PlaceType;
        unsigned ClipDepth;

        UnpackedData()
        {
            Filters = 0;
            CharacterId = 0x40000;
            Matrix.Row0 = xmm_0000000000000000000000003f800000;
            Matrix.Row1 = xmm_00000000000000003f80000000000000;
            Ratio = 0.0f;
            Flags = 0;
            Depth = 0;
            BlendMode = 0;
            Visible = true;
            Name = 0;
        }
    };

    virtual ~GFxPlaceObjectBase();
    virtual void Execute(DisplayObjContainer* container) = 0;
    virtual void ExecuteWithPriority(DisplayObjContainer* container, ActionPriority::Priority priority) = 0;
    virtual void Trace(const char* prefix) = 0;
    virtual bool IsInitImportActionsTag() const = 0;
    virtual bool IsRemoveTag() const = 0;
    virtual void AddToTimelineSnapshot(TimelineSnapshot* snapshot, unsigned frame) = 0;
    virtual CharPosInfoFlags GetFlags() const = 0;
    virtual void Unpack(UnpackedData& data) = 0;
    virtual SwfEventArray* UnpackEventHandlers();
};

// src: PC_PDB_2019 0x142318430
class PlaceObject2Tag : public GFxPlaceObjectBase
{
public:
    virtual SwfEventArray* UnpackEventHandlers();

private:
    unsigned char pData[1];
};

// src: PC_PDB_2019 0x142318430
SwfEventArray* PlaceObject2Tag::UnpackEventHandlers()
{
    const PlaceObject2EventData& eventData = *reinterpret_cast<const PlaceObject2EventData*>(pData);
    SwfEventArray* handlers = 0;
    if (eventData.Flags & PlaceObject2EventData::HasEventHandlers)
    {
        handlers = eventData.EventHandlers;
        if (!handlers)
        {
            UnpackedData data;
            Unpack(data);
            RefCountVImpl* filters = data.Filters;
            handlers = data.EventHandlers;
            if (filters)
                filters->Release();
        }
    }
    return handlers;
}
}
}
}   // namespace ns_Scaleform_GFx_PlaceObject2Tag_UnpackEventHandlers

// @f4 0x142318510  Scaleform/gfx/GFx_SpriteDef.cpp:1141
namespace ns_Scaleform_GFx_PlaceObject3Tag_UnpackEventHandlers {
extern const __m128 xmm_0000000000000000000000003f800000;
extern const __m128 xmm_00000000000000003f80000000000000;

namespace Scaleform
{
struct ArrayDefaultPolicy;
template <class T, int Stat, class Policy>
class ArrayLH;

// src: PC_PDB_2019 0x14210ec90
class RefCountVImpl
{
public:
    void Release();
};

namespace Render
{
// src: PC_PDB_2019 0x1421ad990
class Cxform
{
public:
    Cxform();

private:
    float M[2][4];
};

// src: reasoned from the two rows of the default transform
struct Matrix2F
{
    __m128 Row0;
    __m128 Row1;
};
}

namespace GFx
{
class SwfEvent;
class DisplayObjContainer;
class TimelineSnapshot;
struct CharPosInfoFlags;

namespace ActionPriority
{
enum Priority : int;
}

// src: reasoned from the placement action selected by the tag
enum PlaceActionType : int;

typedef ArrayLH<SwfEvent*, 260, ArrayDefaultPolicy> SwfEventArray;

// src: reasoned from the cached handlers in the tag data
#pragma pack(push, 1)
struct PlaceObject3EventData
{
    enum
    {
        HasEventHandlers = 0x80
    };

    unsigned char Flags;
    SwfEventArray* EventHandlers;
};
#pragma pack(pop)

// src: PC_PDB_2019 0x142314750
class GFxPlaceObjectBase
{
public:
    struct UnpackedData
    {
        // src: reasoned from the placement attributes and their default values
        Render::Cxform ColorTransform;
        Render::Matrix2F Matrix;
        RefCountVImpl* Filters;
        float Ratio;
        unsigned Depth;
        unsigned CharacterId;
        const char* Name;
        unsigned Flags;
        unsigned char BlendMode;
        bool Visible;
        const char* ClassName;
        SwfEventArray* EventHandlers;
        uint32_t BackgroundColor;
        PlaceActionType PlaceType;
        unsigned ClipDepth;

        UnpackedData()
        {
            Filters = 0;
            CharacterId = 0x40000;
            Matrix.Row0 = xmm_0000000000000000000000003f800000;
            Matrix.Row1 = xmm_00000000000000003f80000000000000;
            Ratio = 0.0f;
            Flags = 0;
            Depth = 0;
            BlendMode = 0;
            Visible = true;
            Name = 0;
        }
    };

    virtual ~GFxPlaceObjectBase();
    virtual void Execute(DisplayObjContainer* container) = 0;
    virtual void ExecuteWithPriority(DisplayObjContainer* container, ActionPriority::Priority priority) = 0;
    virtual void Trace(const char* prefix) = 0;
    virtual bool IsInitImportActionsTag() const = 0;
    virtual bool IsRemoveTag() const = 0;
    virtual void AddToTimelineSnapshot(TimelineSnapshot* snapshot, unsigned frame) = 0;
    virtual CharPosInfoFlags GetFlags() const = 0;
    virtual void Unpack(UnpackedData& data) = 0;
    virtual SwfEventArray* UnpackEventHandlers();
};

// src: PC_PDB_2019 0x142318510
class PlaceObject3Tag : public GFxPlaceObjectBase
{
public:
    virtual SwfEventArray* UnpackEventHandlers();

private:
    unsigned char pData[1];
};

// src: PC_PDB_2019 0x142318510
SwfEventArray* PlaceObject3Tag::UnpackEventHandlers()
{
    const PlaceObject3EventData& eventData = *reinterpret_cast<const PlaceObject3EventData*>(pData);
    SwfEventArray* handlers = 0;
    if (eventData.Flags & PlaceObject3EventData::HasEventHandlers)
    {
        handlers = eventData.EventHandlers;
        if (!handlers)
        {
            UnpackedData data;
            Unpack(data);
            RefCountVImpl* filters = data.Filters;
            handlers = data.EventHandlers;
            if (filters)
                filters->Release();
        }
    }
    return handlers;
}
}
}
}   // namespace ns_Scaleform_GFx_PlaceObject3Tag_UnpackEventHandlers
