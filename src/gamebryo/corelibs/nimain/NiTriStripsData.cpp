// Functions of gamebryo/corelibs/nimain/NiTriStripsData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "shared/NiBinaryStream.h"
#include "types/NiObjectGroup.h"

// @f4 0x141bd65a0  gamebryo/corelibs/nimain/NiTriStripsData.cpp:254
namespace ns_NiTriStripsData_LoadBinary {
class NiStream {
public:
    char streamState[0x398];
    NiBinaryStream* m_pkIstr;
    template<class T> void Read(T& value) { m_pkIstr->Read(&value, sizeof(T)); }
};
class NiStream;
class NiTriBasedGeomData;
extern void NiTriBasedGeomData_LoadBinary(NiTriBasedGeomData *self, class NiStream & kStream);
extern void * NiMalloc_uint64(unsigned __int64 stSizeInBytes);
template<class T>
inline void NiStreamLoadBinary(NiStream& stream, T* values, unsigned count) {
    stream.m_pkIstr->Read(values, count * sizeof(T));
}
class NiObjectGroup {
    char allocationState[0x10];
    char* next;
    unsigned allocations;
public:
    void* Allocate(unsigned bytes) {
        char* start = next;
        next += bytes;
        ++allocations;
        return start;
    }
};
class NiTriBasedGeomData {
protected:
    struct Methods {
        void (*geometryMethods[37])();
        NiObjectGroup* (*GetGroup)(NiTriBasedGeomData*);
    } *methods;
    char geometryState[0x68];
    unsigned short m_usTriangles;
    char triangleState[14];
    NiObjectGroup* GetGroup() { return methods->GetGroup(this); }
};
class NiTriStripsData : public NiTriBasedGeomData {
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
public:
    void LoadBinary(NiStream&);
};

// src: PC_PDB_2019 0x141bd65a0
void NiTriStripsData::LoadBinary(NiStream& kStream)
{
    NiTriBasedGeomData_LoadBinary(this, kStream);
    kStream.Read(m_usStrips);
    if (m_usStrips > 0) {
        if (GetGroup()) {
            unsigned bytes = m_usStrips * sizeof(unsigned short);
            m_pusStripLengths = static_cast<unsigned short*>(GetGroup()->Allocate(bytes));
        } else
            m_pusStripLengths = static_cast<unsigned short*>(NiMalloc_uint64(m_usStrips * sizeof(unsigned short)));
        NiStreamLoadBinary(kStream, m_pusStripLengths, m_usStrips);
        bool bHasList;
        kStream.Read(bHasList);
        if (bHasList) {
            unsigned count = static_cast<unsigned short>(m_usTriangles + 2 * m_usStrips);
            if (GetGroup())
                m_pusStripLists = static_cast<unsigned short*>(GetGroup()->Allocate(count * sizeof(unsigned short)));
            else
                m_pusStripLists = static_cast<unsigned short*>(NiMalloc_uint64(count * sizeof(unsigned short)));
            kStream.m_pkIstr->Read(m_pusStripLists, count * sizeof(unsigned short));
        }
    }
}
}   // namespace ns_NiTriStripsData_LoadBinary

// @f4 0x141bd6720  gamebryo/corelibs/nimain/NiTriStripsData.cpp:299
void NiTriBasedGeomData_LinkObject();

void NiTriStripsData_LinkObject(void)
{
    NiTriBasedGeomData_LinkObject();
    return;
}

// @f4 0x141bd6730  gamebryo/corelibs/nimain/NiTriStripsData.cpp:304
void NiTriBasedGeomData_RegisterStreamables();

void NiTriStripsData_RegisterStreamables(void)
{
    NiTriBasedGeomData_RegisterStreamables();
    return;
}

// @f4 0x141bd6740  gamebryo/corelibs/nimain/NiTriStripsData.cpp:309
namespace ns_NiTriStripsData_SaveBinary {

class NiStream {
    unsigned char objectStreamState[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;

public:
    template <class T> void Save(const T* elements, unsigned count = 1)
    {
        output->Write(elements, count * static_cast<unsigned>(sizeof(T)));
    }
};

class NiGeometryData {
public:
    virtual void SaveBinary(NiStream& stream);

private:
    unsigned char geometryState[0x68];
};

class NiTriBasedGeomData : public NiGeometryData {
public:
    void SaveBinary(NiStream& stream) override;

protected:
    unsigned short triangleCount;

private:
    unsigned char triangleState[0xe];
};

class NiTriStripsData : public NiTriBasedGeomData {
public:
    void SaveBinary(NiStream& stream) override;

private:
    unsigned short stripCount;
    unsigned short* stripLengths;
    unsigned short* stripIndices;
};

// src: PC_PDB_2019 0x141bd6740
void NiTriStripsData::SaveBinary(NiStream& kStream)
{
    NiTriBasedGeomData::SaveBinary(kStream);
    kStream.Save(&stripCount);
    if (stripCount) {
        kStream.Save(stripLengths, stripCount);
        bool bHasList = stripIndices != nullptr;
        kStream.Save(&bHasList);
        if (bHasList) {
            unsigned short indexCount = static_cast<unsigned short>(triangleCount + 2 * stripCount);
            kStream.Save(stripIndices, indexCount);
        }
    }
}
}   // namespace ns_NiTriStripsData_SaveBinary

// @f4 0x141bd6840  gamebryo/corelibs/nimain/NiTriStripsData.cpp:328
namespace ns_NiTriStripsData_IsEqual {
// src: RTTI (class name)
class NiTriStripsData;
bool NiTriBasedGeomData_IsEqual(NiTriStripsData* self, NiTriStripsData* other);

// src: RTTI (class name; this is its virtual function slot 31)
class NiTriStripsData {
public:
    uint8_t unk00[0x70];
    uint16_t m_usTriangles;
    uint8_t unk72[0xe];
    uint16_t stripCount;    // 0x80
    uint16_t unk82;
    uint32_t unk84;
    uint16_t* stripLengths; // 0x88
    uint16_t* points;       // 0x90

    bool IsEqual(NiTriStripsData* other);
};

bool NiTriStripsData::IsEqual(NiTriStripsData* pkObject)
{
    if (!NiTriBasedGeomData_IsEqual(this, pkObject))
        return false;
    if (stripCount != pkObject->stripCount)
        return false;
    for (uint32_t i = 0; i < stripCount; ++i) {
        if (stripLengths[i] != pkObject->stripLengths[i])
            return false;
    }
    uint16_t total = stripCount + stripCount + m_usTriangles;
    uint32_t pointCount = total;
    for (uint32_t i = 0; i < pointCount; ++i) {
        if (points[i] != pkObject->points[i])
            return false;
    }
    return true;
}
}   // namespace ns_NiTriStripsData_IsEqual

// @f4 0x141bd69e0  gamebryo/corelibs/nimain/NiTriStripsData.cpp:34
namespace ns_NiTriStripsData_ctor_NiColorA_NiPoint2_DataFlags {
extern const void* const NiTriStripsData_vftable[];

class NiPoint3;
class NiColorA;
class NiPoint2;

namespace NiGeometryData
{
    template <class T>
    class TPtrAllocation
    {
    public:
        T* m_pData;
    };

    enum DataFlags : unsigned int
    {
        DATA_FLAG_NONE = 0
    };
}

using NiGeometryData::DataFlags;

struct NiTriBasedGeomData
{
    unsigned char m_data[128];

protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                       NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                       NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                       NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short a6, DataFlags eNBTMethod, unsigned short usTriangles);
};

struct NiTriStripsData : NiTriBasedGeomData
{
    unsigned short m_usStrips;
    unsigned short m_pad;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;

    NiTriStripsData(unsigned short usVertices,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                    NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                    NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                    DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips,
                    unsigned short* pusStripLengths, unsigned short* pusStripLists);
};

// src: PC_PDB_2019 0x141bd69e0
NiTriStripsData::NiTriStripsData(unsigned short usVertices,
                                 NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                                 NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                                 NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                                 NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                                 DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips,
                                 unsigned short* pusStripLengths, unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, pkColor, pkTexture,
                         (unsigned short)(pkTexture.m_pData != 0), eNBTMethod, usTriangles)
{
    *(const void**)this = NiTriStripsData_vftable;
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace ns_NiTriStripsData_ctor_NiColorA_NiPoint2_DataFlags

// @f4 0x141bd6a80  gamebryo/corelibs/nimain/NiTriStripsData.cpp:47
namespace ns_NiTriStripsData_ctor_ushort_NiColorA_NiPoint2 {
class NiPoint2;
class NiPoint3;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T* pkData) : m_pkData(pkData) {}

        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };

    virtual ~NiGeometryData();

    char geometryDataState[0x70];
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       TPtrAllocation<NiPoint3> pkVertex,
                       TPtrAllocation<NiPoint3> pkNormal,
                       TPtrAllocation<NiColorA> pkColor,
                       TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short usNumTextureSets,
                       DataFlags eNBTMethod,
                       unsigned short usTriangles);

public:
    virtual ~NiTriBasedGeomData();

    unsigned short m_usTriangles;
    unsigned short m_usActiveTriangles;
};

class NiTriStripsData : public NiTriBasedGeomData
{
public:
    NiTriStripsData(unsigned short usVertices,
                    TPtrAllocation<NiPoint3> pkVertex,
                    TPtrAllocation<NiColorA> pkColor,
                    TPtrAllocation<NiPoint2> pkTexture,
                    unsigned short usTriangles,
                    unsigned short usStrips,
                    unsigned short* pusStripLengths,
                    unsigned short* pusStripLists);
    virtual ~NiTriStripsData();

    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};

// src: PC_PDB_2019 0x141bd6a80
NiTriStripsData::NiTriStripsData(unsigned short usVertices,
                                 TPtrAllocation<NiPoint3> pkVertex,
                                 TPtrAllocation<NiColorA> pkColor,
                                 TPtrAllocation<NiPoint2> pkTexture,
                                 unsigned short usTriangles,
                                 unsigned short usStrips,
                                 unsigned short* pusStripLengths,
                                 unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, 0, pkColor, pkTexture, pkTexture.m_pkData ? 1 : 0, NBT_METHOD_NONE, usTriangles)
{
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace ns_NiTriStripsData_ctor_ushort_NiColorA_NiPoint2

// @f4 0x141bd6b10  gamebryo/corelibs/nimain/NiTriStripsData.cpp:60
namespace ns_NiTriStripsData_ctor_NiPoint2_DataFlags {
struct NiPoint2;
struct NiPoint3;
struct NiColorA;

namespace NiGeometryData
{
    enum DataFlags : uint32_t
    {
        DATA_FLAGS_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        T* m_ptr;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    };
}

struct NiTriBasedGeomData
{
    void* vtable;
    uint8_t pad08[0x78];
};

void NiTriBasedGeomData_ctor_ushort(NiTriBasedGeomData* data, uint16_t vertices,
                   NiGeometryData::TPtrAllocation<NiPoint3> vertex,
                   NiGeometryData::TPtrAllocation<NiPoint3> normal,
                   NiGeometryData::TPtrAllocation<NiColorA> color,
                   NiGeometryData::TPtrAllocation<NiPoint2> texture,
                   uint16_t uvSets, NiGeometryData::DataFlags flags, uint16_t triangles);

extern unsigned char NiTriStripsData_vftable[];

struct NiTriStripsData : NiTriBasedGeomData
{
    uint16_t m_usStrips;
    uint8_t pad82[6];
    uint16_t* m_pusStripLengths;
    uint16_t* m_pusStripLists;

    NiTriStripsData(uint16_t usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                    NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                    NiGeometryData::DataFlags eNBTMethod, uint16_t usTriangles,
                    uint16_t usStrips, uint16_t* pusStripLengths, uint16_t* pusStripLists);
};

// src: PC_PDB_2019 0x141bd6b10
NiTriStripsData::NiTriStripsData(uint16_t usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                                 NiGeometryData::TPtrAllocation<NiPoint3> pkNormal,
                                 NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
                                 NiGeometryData::DataFlags eNBTMethod, uint16_t usTriangles,
                                 uint16_t usStrips, uint16_t* pusStripLengths, uint16_t* pusStripLists)
{
    NiTriBasedGeomData* base = this;
    NiGeometryData::TPtrAllocation<NiColorA> color;
    color.m_ptr = nullptr;
    uint16_t uvSets = pkTexture.m_ptr != nullptr ? 1 : 0;

    NiTriBasedGeomData_ctor_ushort(base, usVertices, pkVertex, pkNormal, color, pkTexture, uvSets, eNBTMethod, usTriangles);

    vtable = NiTriStripsData_vftable;
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace ns_NiTriStripsData_ctor_NiPoint2_DataFlags

// @f4 0x141bd6bb0  gamebryo/corelibs/nimain/NiTriStripsData.cpp:72
namespace ns_NiTriStripsData_ctor_ushort_NiPoint2 {
// src: PC_PDB_2019 0x141bd6bb0
class NiPoint2;
class NiPoint3;
class NiColorA;
class NiGeometryData {
public:
    enum DataFlags { NONE = 0 };
    template <class T> class TPtrAllocation { public: T* m_pkData; TPtrAllocation() : m_pkData(0) {} };
    virtual ~NiGeometryData();
    char pad[0x78];
};
class NiTriBasedGeomData : public NiGeometryData {
protected:
    NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles);
};
class NiTriStripsData : public NiTriBasedGeomData {
public:
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};
NiTriStripsData::NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, NiGeometryData::TPtrAllocation<NiPoint3>(), NiGeometryData::TPtrAllocation<NiColorA>(), pkTexture, (unsigned short)(pkTexture.m_pkData != 0), NiGeometryData::NONE, usTriangles)
{
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace ns_NiTriStripsData_ctor_ushort_NiPoint2

// @f4 0x141bd6c40  gamebryo/corelibs/nimain/NiTriStripsData.cpp:84
namespace ns_NiTriStripsData_ctor_NiColorA_DataFlags {
// src: PC_PDB_2019 0x141bd6c40
class NiPoint2;
class NiPoint3;
class NiColorA;
class NiGeometryData {
public:
    enum DataFlags { NONE = 0 };
    template <class T> class TPtrAllocation { public: T* m_pkData; TPtrAllocation() : m_pkData(0) {} };
    virtual ~NiGeometryData();
    char pad[0x78];
};
class NiTriBasedGeomData : public NiGeometryData {
protected:
    NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles);
};
class NiTriStripsData : public NiTriBasedGeomData {
public:
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};
NiTriStripsData::NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, pkColor, NiGeometryData::TPtrAllocation<NiPoint2>(), 0, eNBTMethod, usTriangles)
{
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace ns_NiTriStripsData_ctor_NiColorA_DataFlags

// @f4 0x141bd6cd0  gamebryo/corelibs/nimain/NiTriStripsData.cpp:96
namespace ns_NiTriStripsData_ctor_ushort_NiColorA {
// src: PC_PDB_2019 0x141bd6cd0
class NiPoint2;
class NiPoint3;
class NiColorA;
class NiGeometryData {
public:
    enum DataFlags { NONE = 0 };
    template <class T> class TPtrAllocation { public: T* m_pkData; TPtrAllocation() : m_pkData(0) {} };
    virtual ~NiGeometryData();
    char pad[0x78];
};
class NiTriBasedGeomData : public NiGeometryData {
protected:
    NiTriBasedGeomData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, unsigned short usTriangles);
};
class NiTriShapeData : public NiTriBasedGeomData {
public:
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned int auiTriangles, unsigned short* pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod, unsigned int auiTriangles, unsigned short* pusTriList);
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, unsigned int auiTriangles, unsigned short* pusTriList);
    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;
};
class NiTriStripsData : public NiTriBasedGeomData {
public:
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
    NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
};
NiTriStripsData::NiTriStripsData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex, NiGeometryData::TPtrAllocation<NiColorA> pkColor, unsigned short usTriangles, unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, NiGeometryData::TPtrAllocation<NiPoint3>(), pkColor, NiGeometryData::TPtrAllocation<NiPoint2>(), 0, NiGeometryData::NONE, usTriangles)
{ m_usStrips = usStrips; m_pusStripLengths = pusStripLengths; m_pusStripLists = pusStripLists; }
}   // namespace ns_NiTriStripsData_ctor_ushort_NiColorA

// @f4 0x141bd6d50  gamebryo/corelibs/nimain/NiTriStripsData.cpp:108
namespace ns_NiTriStripsData_ctor_ushort_DataFlags {
class NiPoint2;
class NiPoint3;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T* pkData) : m_pkData(pkData) {}

        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };

    virtual ~NiGeometryData();

    char geometryDataState[0x70];
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       TPtrAllocation<NiPoint3> pkVertex,
                       TPtrAllocation<NiPoint3> pkNormal,
                       TPtrAllocation<NiColorA> pkColor,
                       TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short usNumTextureSets,
                       DataFlags eNBTMethod,
                       unsigned short usTriangles);

public:
    virtual ~NiTriBasedGeomData();

    unsigned short m_usTriangles;
    unsigned short m_usActiveTriangles;
};

class NiTriStripsData : public NiTriBasedGeomData
{
public:
    NiTriStripsData(unsigned short usVertices,
                    TPtrAllocation<NiPoint3> pkVertex,
                    TPtrAllocation<NiPoint3> pkNormal,
                    DataFlags eNBTMethod,
                    unsigned short usTriangles,
                    unsigned short usStrips,
                    unsigned short* pusStripLengths,
                    unsigned short* pusStripLists);
    virtual ~NiTriStripsData();

    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};

// src: PC_PDB_2019 0x141bd6d50
NiTriStripsData::NiTriStripsData(unsigned short usVertices,
                                 TPtrAllocation<NiPoint3> pkVertex,
                                 TPtrAllocation<NiPoint3> pkNormal,
                                 DataFlags eNBTMethod,
                                 unsigned short usTriangles,
                                 unsigned short usStrips,
                                 unsigned short* pusStripLengths,
                                 unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, pkNormal, 0, 0, 0, eNBTMethod, usTriangles)
{
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace ns_NiTriStripsData_ctor_ushort_DataFlags

// @f4 0x141bd6de0  gamebryo/corelibs/nimain/NiTriStripsData.cpp:120
namespace ns_NiTriStripsData_ctor_ushort_NiGeometryData {
class NiPoint2;
class NiPoint3;
class NiColorA;

class NiGeometryData
{
public:
    enum DataFlags
    {
        NBT_METHOD_NONE = 0
    };

    template <class T>
    class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T* pkData) : m_pkData(pkData) {}

        const T* m_pkData;
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation(T* pkData) : TConstPtrAllocation<T>(pkData) {}
    };

    virtual ~NiGeometryData();

    char geometryDataState[0x70];
};

class NiTriBasedGeomData : public NiGeometryData
{
protected:
    NiTriBasedGeomData(unsigned short usVertices,
                       TPtrAllocation<NiPoint3> pkVertex,
                       TPtrAllocation<NiPoint3> pkNormal,
                       TPtrAllocation<NiColorA> pkColor,
                       TPtrAllocation<NiPoint2> pkTexture,
                       unsigned short usNumTextureSets,
                       DataFlags eNBTMethod,
                       unsigned short usTriangles);

public:
    virtual ~NiTriBasedGeomData();

    unsigned short m_usTriangles;
    unsigned short m_usActiveTriangles;
};

class NiTriStripsData : public NiTriBasedGeomData
{
public:
    NiTriStripsData(unsigned short usVertices,
                    TPtrAllocation<NiPoint3> pkVertex,
                    unsigned short usTriangles,
                    unsigned short usStrips,
                    unsigned short* pusStripLengths,
                    unsigned short* pusStripLists);
    virtual ~NiTriStripsData();

    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};

// src: PC_PDB_2019 0x141bd6de0
NiTriStripsData::NiTriStripsData(unsigned short usVertices,
                                 TPtrAllocation<NiPoint3> pkVertex,
                                 unsigned short usTriangles,
                                 unsigned short usStrips,
                                 unsigned short* pusStripLengths,
                                 unsigned short* pusStripLists)
    : NiTriBasedGeomData(usVertices, pkVertex, 0, 0, 0, 0, NBT_METHOD_NONE, usTriangles)
{
    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;
}
}   // namespace ns_NiTriStripsData_ctor_ushort_NiGeometryData

// @f4 0x141bd6e60  gamebryo/corelibs/nimain/NiTriStripsData.cpp:142
namespace ns_NiTriStripsData_ctor {
struct NiTriStripsData
{
	void** pVtable;
	char pad08[0x78];
	unsigned short m_usStrips;
	char pad82[0x6];
	unsigned __int64 m_pusStripLengths;
	unsigned __int64 m_pusStripLists;
};
extern void* NiTriStripsData_vftable[];
void NiTriBasedGeomData_ctor(NiTriStripsData* apThis);

NiTriStripsData* NiTriStripsData_ctor(NiTriStripsData* apThis)
{
	NiTriBasedGeomData_ctor(apThis);
	apThis->pVtable = NiTriStripsData_vftable;
	apThis->m_usStrips = 0;
	apThis->m_pusStripLengths = 0;
	apThis->m_pusStripLists = 0;
	return apThis;
}
}   // namespace ns_NiTriStripsData_ctor

// @f4 0x141bd6fa0  gamebryo/corelibs/nimain/NiTriStripsData.cpp:199
namespace ns_NiTriStripsData_GetTriangleIndices {
// src: RTTI (.?AVNiTriStripsData@@); fields from this function, names from the modding community (Gamebryo)
class NiPoint3;
class NiColorA;
class NiPoint2;
class NiAdditionalGeometryData;
class NiTriStripsData {
public:
    virtual ~NiTriStripsData();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    NiPoint3* VertexA_Ptr;
    NiPoint3* NormalA_Ptr;
    NiColorA* ColorA_Ptr;
    NiPoint2* TextureA_Ptr;
    void* unk50;
    void* unk58;
    NiAdditionalGeometryData* m_spAdditionalGeomData_m_pObject;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    uint16_t* stripLengths;  // 88
    uint16_t* stripLists;    // 90
};

// src: modding community (NiTriBasedGeomData::GetTriangleIndices, overridden by NiTriStripsData) and RTTI. Finds the
// strip that holds triangle index and returns its three vertex indices, swapping the first two on odd triangles so
// every triangle keeps the same winding.
void GetTriangleIndices(const NiTriStripsData* data, uint16_t i, uint16_t& i0, uint16_t& i1, uint16_t& i2)
{
    uint16_t* strip = data->stripLists;
    uint16_t triangles;
    uint16_t j = 0;
    while (i >= (triangles = data->stripLengths[j] - 2)) {
        i -= triangles;
        strip += data->stripLengths[j++];
    }
    if (i & 1) {
        i0 = strip[i + 1];
        i1 = strip[i];
    } else {
        i0 = strip[i];
        i1 = strip[i + 1];
    }
    i2 = strip[i + 2];
}
}   // namespace ns_NiTriStripsData_GetTriangleIndices

// @f4 0x141bd7040  gamebryo/corelibs/nimain/NiTriStripsData.cpp:393
namespace ns_NiTriStripsData_SetData {
typedef uint64_t (*StoredCallback1)();
typedef void (*StoredCallback2)(uint64_t, uint64_t);

void NiTriStripsData_SetData(int64_t *self,uint16_t usStrips,int64_t pusStripLengths,int64_t pusStripLists)

{

  int64_t value1;

  value1 = (*reinterpret_cast<const StoredCallback1*>((*self + 0x128)))();

  if (value1 != 0) {

    (*reinterpret_cast<const StoredCallback2*>((*self + 0x130)))((uint64_t)(self), (uint64_t)(0));

  }

  *(uint16_t *)(self + 0x10) = usStrips;

  self[0x11] = pusStripLengths;

  self[0x12] = pusStripLists;

  return;

}
}   // namespace ns_NiTriStripsData_SetData

// @f4 0x141bd70b0  gamebryo/corelibs/nimain/NiTriStripsData.cpp:164
namespace ns_NiTriStripsData_Replace {
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

void NiFree(void* pMemory);

class NiObjectGroup
{
public:
    ~NiObjectGroup();

    uint32_t m_uiSize;       // 0x00, set by the constructor (guess name)
    void*    m_pvBuffer;     // 0x08, NiMalloc'd, freed by the destructor (guess name)
    void*    m_pvFree;       // 0x10 (guess name)
    uint32_t m_uiRefCount;   // 0x18

    // Inline in the source (no out-of-line copy); delete expands to dtor + Deallocate.

    void DecRefCount()
    {
        if (--m_uiRefCount == 0)
        {
            this->~NiObjectGroup();
            MemoryManager::GetSingleton().Deallocate(this, false);
        }
    }
};

// Virtual slots before the group accessor are placeholders; GetGroup (slot 0x128) is a reasoned name.
class NiTriStripsData
{
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot0A();
    virtual void VSlot0B();
    virtual void VSlot0C();
    virtual void VSlot0D();
    virtual void VSlot0E();
    virtual void VSlot0F();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot1A();
    virtual void VSlot1B();
    virtual void VSlot1C();
    virtual void VSlot1D();
    virtual void VSlot1E();
    virtual void VSlot1F();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual NiObjectGroup* GetGroup();   // slot 0x128

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint16_t m_usTriangles;              // 0x70, NiTriBasedGeomData triangle count
    uint16_t usUnknown72;                // meaning unknown
    uint32_t uiUnknown74;                // meaning unknown
    uint64_t uiUnknown78;                // meaning unknown
    uint16_t m_usStrips;                 // 0x80
    uint16_t usUnknown82;                // meaning unknown
    uint32_t uiUnknown84;                // meaning unknown
    uint16_t* m_pusStripLengths;         // 0x88
    uint16_t* m_pusStripLists;           // 0x90

    void Replace(unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists);
};

// src: PC_PDB_2019 0x141bd70b0
void NiTriStripsData::Replace(unsigned short usStrips, unsigned short* pusStripLengths, unsigned short* pusStripLists)
{
    if (GetGroup())
    {
        if (pusStripLengths != m_pusStripLengths)
            GetGroup()->DecRefCount();
        if (pusStripLists != m_pusStripLists)
            GetGroup()->DecRefCount();
    }
    else
    {
        if (pusStripLengths != m_pusStripLengths)
            NiFree(m_pusStripLengths);
        if (pusStripLists != m_pusStripLists)
            NiFree(m_pusStripLists);
    }

    m_usStrips = usStrips;
    m_pusStripLengths = pusStripLengths;
    m_pusStripLists = pusStripLists;

    m_usTriangles = 0;
    for (unsigned short i = 0; i < usStrips; i++)
        m_usTriangles += pusStripLengths[i] - 2;
}
}   // namespace ns_NiTriStripsData_Replace

// @f4 0x141bd7220  gamebryo/corelibs/nimain/NiTriStripsData.cpp:239
extern "C" void NiTriStripsData_GetStripData(void* self, uint16_t* out0, uint64_t* out1, uint64_t* out2, uint32_t* out3)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *out0 = *reinterpret_cast<uint16_t*>(p + 0x80);
    *out1 = *reinterpret_cast<uint64_t*>(p + 0x88);
    *out2 = *reinterpret_cast<uint64_t*>(p + 0x90);
    uint16_t a = *reinterpret_cast<uint16_t*>(p + 0x70);
    uint16_t b = *reinterpret_cast<uint16_t*>(p + 0x80);
    *out3 = static_cast<uint32_t>(static_cast<uint16_t>(a + b + b));
}

// @f4 0x141bd7260  gamebryo/corelibs/nimain/NiTriStripsData.cpp:376
namespace ns_NiTriStripsData_GetBlockAllocationSize {
// Returns the base strip index.  src: traced callee
extern "C" int NiObject_GetBlockAllocationSize(void* self);

// The strip data object.  src: RTTI (NiTriStripsData)
struct NiTriStripsData {
    uint8_t m_pad00[0x70];
    uint16_t m_uField70;   // +0x70
    uint8_t m_pad72[0x0e];
    uint16_t m_uField80;   // +0x80
};

// Returns the total index count.
// src: RTTI (NiTriStripsData, virtual function slot 36)
int NiTriStripsData_GetBlockAllocationSize(NiTriStripsData* self)
{
    uint16_t& uField80 = self->m_uField80;
    uint16_t uSum = (uint16_t)(uField80 + uField80 + self->m_uField70);
    uint32_t uCount = (uint32_t)(uSum + uField80) * 2;

    return NiObject_GetBlockAllocationSize(self) + uCount;
}
}   // namespace ns_NiTriStripsData_GetBlockAllocationSize

// @f4 0x141bd72b0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiObjectGroup_dtor(void*, int);

void* NiObjectGroup_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiObjectGroup_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141bd7310
namespace ns_NiTriStripsData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiTriStripsData;

void NiTriStripsData_dtor(NiTriStripsData* object);  // NiTriStripsData's destructor

// src: RTTI (slot 0 of NiTriStripsData's vtable, .?AVNiTriStripsData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiTriStripsData* object, unsigned int flags)
{
    NiTriStripsData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiTriStripsData_scalar_deleting_dtor

// @f4 0x141bd73a0  gamebryo/corelibs/nimain/NiObjectGroup.inl:24
namespace ns_NiObjectGroup_DecRefCount {
extern "C" void NiObjectGroup_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;


extern "C" void NiObjectGroup_DecRefCount(NiObjectGroup* self)
{
    if (--self->m_uiRefCount != 0) {
        return;
    }
    NiObjectGroup_dtor(self);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
}
}   // namespace ns_NiObjectGroup_DecRefCount

// @f4 0x141bd73f0  gamebryo/corelibs/nimain/NiTriStripsData.h:25
namespace ns_NiTriStripsData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiTriStripsData_ms_RTTI;

class NiTriStripsData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiTriStripsData::GetRTTI() const
{
    return &NiTriStripsData_ms_RTTI;
}
}   // namespace ns_NiTriStripsData_GetRTTI

// @f4 0x141bd7400  gamebryo/corelibs/nimain/NiTriStripsData.inl:28
namespace ns_NiTriStripsData_GetStripLengthSum {
struct NiTriStripsData {
    char unk00[0x70];
    unsigned short m_usTriangles;    // 70
    char unk72[0xe];
    unsigned short m_usStrips;   // 80
    int GetStripLengthSum() const;
};

// src: reasoned; the base count plus two per pair. Name unknown.
int NiTriStripsData::GetStripLengthSum() const
{
    return m_usTriangles + m_usStrips * 2;
}
}   // namespace ns_NiTriStripsData_GetStripLengthSum

// @f4 0x141bd7410  gamebryo/corelibs/nimain/NiTriStripsData.h:83
class NiTriStripsData;

NiTriStripsData* NiTriStripsData_IsTriStripsData(NiTriStripsData* self)
{
    return self;
}

// @f4 0x142af0190  gamebryo/corelibs/nimain/NiTriStripsData.cpp:22
namespace ns_init_NiTriStripsData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiTriStripsData_ms_RTTI;
extern TypeInfo NiTriBasedGeomData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiTriStripsData type by name.  src: STRING "NiTriStripsData"
void init_NiTriStripsData_ms_RTTI()
{
    NiRTTI_ctor(&NiTriStripsData_ms_RTTI, "NiTriStripsData", &NiTriBasedGeomData_ms_RTTI);
}
}   // namespace ns_init_NiTriStripsData_ms_RTTI
