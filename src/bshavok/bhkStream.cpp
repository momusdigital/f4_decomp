// Functions of bshavok/bhkStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include <atomic>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "shared/NiBinaryStream.h"
#include "shared/VirtualObject.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "types/NiStream.h"
#include "types/NiSearchPath.h"

// @f4 0x141db9990  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:691
// Clears the top bit of each 32-bit lane of the vector (the absolute value of four floats) and returns it.
__m128i hkMath_quadFabs_bhkStream(const __m128i* value)
{
    return _mm_srli_epi32(_mm_slli_epi32(*value, 1), 1);
}

// @f4 0x141db99b0  bshavok/bhkStream.cpp:24
extern unsigned int CurrentLayout;
void bhkStream_SetSaveTargetLayout(unsigned int value)
{
    CurrentLayout = value;
}

// @f4 0x141db99c0  bshavok/bhkStream.cpp:28
extern unsigned int CurrentLayout;
unsigned int bhkStream_GetSaveTargetLayout()
{
    return CurrentLayout;
}

// @f4 0x141db99d0  bshavok/bhkStream.cpp:39
namespace ns_bhkStream_SaveBinary_hkVector4f {
// src: PC_PDB_2019 0x141db99d0






template <class T>
inline void NiStreamSaveBinary(NiStream& arStream, const T& arValue)
{
    arStream.m_pkOstr->Write(&arValue, sizeof(T));
}

namespace bhkStream
{
    int SaveBinary(NiStream& arStream, hkArray<hkVector4f, hkContainerHeapAllocator>& arArray)
    {
        int ielements = arArray.getSize();
        NiStreamSaveBinary(arStream, ielements);
        int bytesWritten = ielements * sizeof(hkVector4f);
        for (int i = 0; i < ielements; ++i)
        {
            hkVector4f hke = arArray[i];
            NiStreamSaveBinary(arStream, hke);
        }
        return bytesWritten;
    }
}
}   // namespace ns_bhkStream_SaveBinary_hkVector4f

// @f4 0x141db9a90  bshavok/bhkStream.cpp:63
namespace ns_bhkStream_LoadBinary_hkVector4f {
extern __declspec(thread) uint32_t etMemContextS;
struct AllocationContext {
    unsigned int previous;
    void Enter(unsigned int value) {
        previous = etMemContextS;
        etMemContextS = value;
    }
    void Leave() { etMemContextS = previous; }
};
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual unsigned int GetPosition() const;
    virtual void SetEndianSwap(bool swap);
    virtual size_t Read(void* destination, size_t size);

    size_t position;
    void ReadBytes(void* destination, size_t size) {
        position += Read(destination, size);
    }
};

class NiSearchPath;
class NiStream {
public:
    virtual ~NiStream();
    char m_BSStreamHeader[456];
    char m_kGroups[48];
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    char m_kObjects[32];
    char m_kObjectSizes[32];
    char m_kTopObjects[32];
    char m_kFixedStrings[32];
    NiBinaryStream* m_pkIstr;
};
namespace bhkStream {
// src: PC_PDB_2019 0x141db9a90
int LoadBinary(NiStream& arStream, hkArray<hkVector4f, hkContainerHeapAllocator>& arArray)
{
    AllocationContext scope;
    scope.Enter(0x32);
    unsigned int ielements = 0;
    arStream.m_pkIstr->ReadBytes(&ielements, sizeof(ielements));
    arArray.clearAndDeallocate();
    arArray.setSize(static_cast<int>(ielements));
    int bytes = static_cast<int>(ielements * sizeof(hkVector4f));
    for (unsigned int index = 0; index < ielements; ++index)
        arStream.m_pkIstr->ReadBytes(&arArray[index], sizeof(hkVector4f));
    scope.Leave();
    return bytes;
}
}
}   // namespace ns_bhkStream_LoadBinary_hkVector4f

// @f4 0x141db9bc0  bshavok/bhkStream.cpp:206
namespace ns_bhkStream_SaveBinary_uint {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

int bhkStream_SaveBinary_hkArray(int64_t arStream,int64_t *arArray)
{
  int value1;
  int64_t *value2;
  int64_t value3;
  int64_t value4;
  int index;
  int ielements [2];
  uint32_t iv [2];

  ielements[0] = (int)arArray[1];
  value2 = *(int64_t **)(arStream + 0x3a0);
  value3 = ((Callback3R)(*(uint64_t *)(*value2 + 0x30)))((uint64_t)(value2), (uint64_t)(ielements), (uint64_t)(4));
  index = 0;
  value2[1] = value2[1] + value3;
  value1 = ielements[0] * 4;
  if (0 < ielements[0]) {
    value3 = 0;
    do {
      value2 = *(int64_t **)(arStream + 0x3a0);
      iv[0] = *(uint32_t *)(value3 + *arArray);
      value4 = ((Callback3R)(*(uint64_t *)(*value2 + 0x30)))((uint64_t)(value2), (uint64_t)(iv), (uint64_t)(4));
      index = index + 1;
      value3 = value3 + 4;
      value2[1] = value2[1] + value4;
    } while (index < ielements[0]);
  }
  return value1;
}
}   // namespace ns_bhkStream_SaveBinary_uint

// @f4 0x141db9e00  bshavok/bhkStream.cpp:127
namespace ns_bhkStream_SaveBinary_hknpShape {
// src: PC_PDB_2019 0x141db9e00

class hkStructureLayout
{
public:
    struct LayoutRules
    {
        unsigned char m_bytesInPointer;
        unsigned char m_littleEndian;
        unsigned char m_reusePaddingOptimization;
        unsigned char m_emptyBaseClassOptimization;
    };
    hkStructureLayout() throw();
    hkStructureLayout(const LayoutRules& rules) throw();
protected:
    LayoutRules m_rules;
};

class hkPackfileWriter
{
public:
    class AddObjectListener;
    struct Options
    {
        Options()
            : m_userTag(0), m_writeMetaInfo(false), m_writeSerializedFalse(false), m_contentsVersion(0)
        {
        }
        unsigned int m_userTag;
        hkStructureLayout m_layout;
        bool m_writeMetaInfo;
        bool m_writeSerializedFalse;
        const char* m_contentsVersion;
        hkArray<unsigned short> m_truePredicates;
    };
};

namespace hkSerializeUtil
{
    enum SaveOptionBits
    {
        SAVE_DEFAULT = 0x00,
        SAVE_TEXT_FORMAT = 0x01,
        SAVE_SERIALIZE_IGNORED_MEMBERS = 0x02,
        SAVE_WRITE_ATTRIBUTES = 0x04,
        SAVE_CONCISE = 0x08
    };
    struct SaveOptions : public hkFlags<SaveOptionBits, int>
    {
        SaveOptions(SaveOptionBits b = SAVE_DEFAULT) : hkFlags<SaveOptionBits, int>(b) {}
    };
    hkResult savePackfile(const void* object, const hkClass& klass, hkStreamWriter* writer,
        const hkPackfileWriter::Options& opts,
        hkPackfileWriter::AddObjectListener* listener = 0,
        SaveOptions options = SAVE_DEFAULT) throw();
}


extern "C" const hkClass* hknpShape_staticClass() throw();
extern "C" const hkStructureLayout::LayoutRules hkStructureLayout_MsvcAmd64LayoutRules;

class NiBinaryStream
{
public:
    virtual void V00() throw();
    virtual void V01() throw();
    virtual void Seek() throw();
    virtual void GetPosition() throw();
    virtual void GetBufferInfo() throw();
    virtual void DoRead() throw();
    virtual unsigned __int64 Write(void const* buf, size_t numBytes) throw();
    unsigned __int64 m_uiStreamPos;
    void Save(const void* buf, unsigned int n) { m_uiStreamPos += Write(buf, n); }
};

class NiStream
{
public:
    virtual ~NiStream();
    unsigned __int64 unk008;
    unsigned __int64 unk010;
    unsigned __int64 unk018;
    unsigned __int64 unk020;
    unsigned __int64 unk028;
    unsigned __int64 unk030;
    unsigned __int64 unk038;
    unsigned __int64 unk040;
    unsigned __int64 unk048;
    unsigned __int64 unk050;
    unsigned __int64 unk058;
    unsigned __int64 unk060;
    unsigned __int64 unk068;
    unsigned __int64 unk070;
    unsigned __int64 unk078;
    unsigned __int64 unk080;
    unsigned __int64 unk088;
    unsigned __int64 unk090;
    unsigned __int64 unk098;
    unsigned __int64 unk0A0;
    unsigned __int64 unk0A8;
    unsigned __int64 unk0B0;
    unsigned __int64 unk0B8;
    unsigned __int64 unk0C0;
    unsigned __int64 unk0C8;
    unsigned __int64 unk0D0;
    unsigned __int64 unk0D8;
    unsigned __int64 unk0E0;
    unsigned __int64 unk0E8;
    unsigned __int64 unk0F0;
    unsigned __int64 unk0F8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1A0;
    unsigned __int64 unk1A8;
    unsigned __int64 unk1B0;
    unsigned __int64 unk1B8;
    unsigned __int64 unk1C0;
    unsigned __int64 unk1C8;
    unsigned __int64 unk1D0;
    unsigned __int64 unk1D8;
    unsigned __int64 unk1E0;
    unsigned __int64 unk1E8;
    unsigned __int64 unk1F0;
    unsigned __int64 unk1F8;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    unsigned __int64 unk318;
    unsigned __int64 m_kObjects_m_pBase;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 m_kObjectSizes_m_pBase;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 m_kTopObjects_m_pBase;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 m_kFixedStrings_m_pBase;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};


namespace bhkStream { int SaveBinary(NiStream& arStream, hknpShape const* apShape) throw(); }

int bhkStream::SaveBinary(NiStream& arStream, hknpShape const* apShape) throw()
{
    int bytesWritten = 0;
    int isize;

    // Q14: isize is cleared at the start of each branch (the compiler merges the two stores ahead of the test); a single
    // initialiser at the declaration gives a different callee-saved register assignment.
    if (apShape) {
        isize = 0;
        hkPackfileWriter::Options opt;
        {
            hkStructureLayout layout(hkStructureLayout_MsvcAmd64LayoutRules);
            opt.m_layout = layout;
        }
        hkArray<char, hkContainerHeapAllocator> tempPackfileBuffer;
        hkOstream out(tempPackfileBuffer);

        hkSerializeUtil::savePackfile(apShape, *hknpShape_staticClass(), out.getStreamWriter(), opt);

        isize = tempPackfileBuffer.getSize();
        arStream.m_pkOstr->Save(&isize, sizeof(isize));
        bytesWritten += sizeof(isize);
        if (isize) {
            arStream.m_pkOstr->Save(tempPackfileBuffer.begin(), isize);
            bytesWritten += isize;
        }
    } else {
        isize = 0;
        arStream.m_pkOstr->Save(&isize, sizeof(isize));
        bytesWritten += sizeof(isize);
    }
    return bytesWritten;
}
}   // namespace ns_bhkStream_SaveBinary_hknpShape

// @f4 0x141dba100  bshavok/bhkStream.cpp:295
class DispatchInterface_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_64 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_82 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_a0 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_be {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_dc {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_fa {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_118 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_136 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t bhkStream_SaveBinary_hkQsTransformf(uint64_t arStream, uint64_t arTransf)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arStream + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_28*>(value1)->Invoke(arTransf, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arStream + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_46*>(value5)->Invoke(arTransf + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arStream + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_64*>(value9)->Invoke(arTransf + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arStream + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_82*>(value13)->Invoke(arTransf + 0x10, 4);
    *reinterpret_cast<uint64_t*>(value13 + 0x8) = (*reinterpret_cast<const uint64_t*>(value13 + 0x8) + callResult4);
    const uint64_t value17 = *reinterpret_cast<const uint64_t*>(arStream + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_a0*>(value17)->Invoke(arTransf + 0x14, 4);
    *reinterpret_cast<uint64_t*>(value17 + 0x8) = (*reinterpret_cast<const uint64_t*>(value17 + 0x8) + callResult5);
    const uint64_t value21 = *reinterpret_cast<const uint64_t*>(arStream + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface_be*>(value21)->Invoke(arTransf + 0x18, 4);
    *reinterpret_cast<uint64_t*>(value21 + 0x8) = (*reinterpret_cast<const uint64_t*>(value21 + 0x8) + callResult6);
    const uint64_t value25 = *reinterpret_cast<const uint64_t*>(arStream + 0x3a0);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface_dc*>(value25)->Invoke(arTransf + 0x1c, 4);
    *reinterpret_cast<uint64_t*>(value25 + 0x8) = (*reinterpret_cast<const uint64_t*>(value25 + 0x8) + callResult7);
    const uint64_t value29 = *reinterpret_cast<const uint64_t*>(arStream + 0x3a0);
    const uint64_t callResult8 = reinterpret_cast<DispatchInterface_fa*>(value29)->Invoke(arTransf + 0x20, 4);
    *reinterpret_cast<uint64_t*>(value29 + 0x8) = (*reinterpret_cast<const uint64_t*>(value29 + 0x8) + callResult8);
    const uint64_t value33 = *reinterpret_cast<const uint64_t*>(arStream + 0x3a0);
    const uint64_t callResult9 = reinterpret_cast<DispatchInterface_118*>(value33)->Invoke(arTransf + 0x24, 4);
    *reinterpret_cast<uint64_t*>(value33 + 0x8) = (*reinterpret_cast<const uint64_t*>(value33 + 0x8) + callResult9);
    const uint64_t value37 = *reinterpret_cast<const uint64_t*>(arStream + 0x3a0);
    const uint64_t callResult10 = reinterpret_cast<DispatchInterface_136*>(value37)->Invoke(arTransf + 0x28, 4);
    *reinterpret_cast<uint64_t*>(value37 + 0x8) = (*reinterpret_cast<const uint64_t*>(value37 + 0x8) + callResult10);
    return callResult10;
}

// @f4 0x141dba260  bshavok/bhkStream.cpp:319
namespace ns_bhkStream_LoadBinary_hkQsTransformf {
// src: PC_PDB_2019 0x141dba260
// void bhkStream::LoadBinary(NiStream& arStream, hkQsTransformf& arTransf) (BSHavok/bhkStream.cpp): reads a
// translation, a rotation quaternion and a scale (three, four and three floats) from the stream.



// src: Gamebryo (NiStreamLoadBinary)
inline void NiStreamLoadBinary(NiStream& arStream, float& afValue)
{
    arStream.m_pkIstr->Read(&afValue, sizeof(float));
}

namespace bhkStream {
    void LoadBinary(NiStream& arStream, hkQsTransformf& arTransf);
}

void bhkStream::LoadBinary(NiStream& arStream, hkQsTransformf& arTransf)
{
    float x, y, z, w;
    NiStreamLoadBinary(arStream, x);
    NiStreamLoadBinary(arStream, y);
    NiStreamLoadBinary(arStream, z);
    arTransf.m_translation.set(x, y, z, 0.0f);
    NiStreamLoadBinary(arStream, x);
    NiStreamLoadBinary(arStream, y);
    NiStreamLoadBinary(arStream, z);
    NiStreamLoadBinary(arStream, w);
    arTransf.m_rotation.m_vec.set(x, y, z, w);
    NiStreamLoadBinary(arStream, x);
    NiStreamLoadBinary(arStream, y);
    NiStreamLoadBinary(arStream, z);
    arTransf.m_scale.set(x, y, z, 0.0f);
}
}   // namespace ns_bhkStream_LoadBinary_hkQsTransformf

// @f4 0x141dbac00  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
namespace ns_NiBinaryStreamSave_hkVector4f {


// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& os, T* pValue, uint32_t uiNumEls)
{
    uint32_t elementSize = sizeof(T);
    os.Write(pValue, uiNumEls * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<hkVector4f>(NiBinaryStream& stream, hkVector4f* values, uint32_t count)
{
    uint32_t elementSize = sizeof(hkVector4f);
    stream.Write(values, count * elementSize);
}
}   // namespace ns_NiBinaryStreamSave_hkVector4f

// @f4 0x141dbac20  gamebryo/corelibs/nimain/NiStream.inl:48
struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void NiStreamSaveBinary_hkVector4f(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 16);
    vo->total += value;
}

// @f4 0x141dbac50  Havok/common/serialize/resource/hkObjectResource.h:43
namespace ns_hkObjectResource_stealContents_hkRootLevelContainer {
class hkBuiltinTypeRegistry {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t getTypeInfoRegistry() = 0;
};
uint64_t hkRootLevelContainer_staticClass();
uint64_t hkClass_getName(uint64_t);
typedef uint64_t (*HelperCallback_4e)(uint64_t, uint64_t, uint64_t);

extern uint64_t hkSingleton_hkBuiltinTypeRegistry_s_instance;

void hkObjectResource_stealContents_hkRootLevelContainer(uint64_t self)
{
    const uint64_t value1 = hkSingleton_hkBuiltinTypeRegistry_s_instance;
    const uint64_t callResult1 = reinterpret_cast<hkBuiltinTypeRegistry*>(value1)->getTypeInfoRegistry();
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t callResult2 = hkRootLevelContainer_staticClass();
    const uint64_t callResult3 = hkClass_getName(callResult2);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value4 + 0x48);
    reinterpret_cast<HelperCallback_4e>(value7)(self, callResult3, callResult1);
    return;
}
}   // namespace ns_hkObjectResource_stealContents_hkRootLevelContainer
