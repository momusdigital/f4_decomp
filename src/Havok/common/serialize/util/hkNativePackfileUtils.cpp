// Functions of Havok/common/serialize/util/hkNativePackfileUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/StackAlloc.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "types/hkPackfileSectionHeader.h"
#include "types/hkClassNameRegistry.h"
#include "types/hkResource.h"

// @f4 0x14174a0e0  Havok/common/serialize/util/hkNativePackfileUtils.cpp:129
namespace ns_hkNativePackfileUtils_load {
class hkTypeInfoRegistry;
struct Object;
struct hkMemoryAllocator;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58;
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual Object5* blockAlloc(int);
};

struct Object3
{
    uint8_t pad0[0x28];
    Object4* m28;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0xf];
    void* m20;
    void* m28;
};

struct Object6
{
    void* m0;
    int m8;
    unsigned int mc;
};

struct Object7
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void* bufFree(void*, int);
};

struct StackObj30
{
    Object3* m0;
    int m8;
    unsigned int mc;
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char LOCALNAMESPACE_hkNativeResource_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserve(void*, void*, void*, int, int);
int hkNativePackfileUtils_getRequiredBufferSize(void*, int);
void* hkNativePackfileUtils_load_2(void*, int, void*, int, void*);
void* hkArray_char_hkContainerHeapAllocator_swap(Object6*, void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

Object5* hkNativePackfileUtils_load(void* packfileData, int dataSize, void* userRegistry)
{
    StackObj30 buf;
    int tmp2;
    buf.mc = 0x80000000;
    buf.m0 = 0;
    buf.m8 = 0;
    int result = hkNativePackfileUtils_getRequiredBufferSize(packfileData, dataSize);
    int cap = (int)(buf.mc & 0x3fffffff);
    if (cap < result)
    {
        int doubled = cap + cap;
        int reserveSize = result < doubled ? doubled : result;
        hkArrayUtil_reserve(&tmp2, &hkContainerHeapAllocator_s_alloc, &buf, reserveSize, 1);
    }
    buf.m8 = result;
    void* result3 = hkNativePackfileUtils_load_2(packfileData, dataSize, buf.m0, result, userRegistry);
    Object* result4 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object5* result5 = result4->m58->blockAlloc(0x30);
    Object5* value11;
    if (result5 != 0)
    {
        void* value6 = buf.m0->m28->m0;
        result5->m0 = LOCALNAMESPACE_hkNativeResource_vftable;
        result5->m8 = 0xffff0001;
        Object6* sub = (Object6*)&result5->m10;
        sub->m0 = 0;
        sub->m8 = 0;
        sub->mc = 0x80000000;
        result5->m20 = result3;
        result5->m28 = value6;
        hkArray_char_hkContainerHeapAllocator_swap(sub, &buf);
        value11 = result5;
    }
    else
    {
        value11 = 0;
    }
    buf.m8 = 0;
    if ((int)buf.mc >= 0)
    {
        ((Object7*)hkContainerHeapAllocator_s_alloc)->bufFree(buf.m0, (int)(buf.mc & 0x3fffffff));
    }
    return value11;
}
}   // namespace ns_hkNativePackfileUtils_load

// @f4 0x14174a220  Havok/common/serialize/util/hkNativePackfileUtils.cpp:170
namespace ns_hkNativePackfileUtils_getRequiredBufferSize {
typedef int64_t code_t(...);


uint64_t hkPackfileHeader_getSectionHeader(uint64_t a1,int64_t a2,int a3) throw();
int32_t hkNativePackfileUtils_getRequiredBufferSize(int64_t packfileData)
{
  uint64_t sectionHeader;
  uint32_t u2;
  int32_t i4;
  uint32_t u3;

  u2 = 0;
  u3 = 0;
  i4 = 0;
  if (0 < *(int *)(0x14 + packfileData)) {
    do {
      sectionHeader = hkPackfileHeader_getSectionHeader(packfileData,packfileData,i4);
      u3 = u3 + (*(int *)(sectionHeader + 36) - *(int *)(sectionHeader + 0x20)) / 0xc;
      u2 = u2 + ((*(int *)(sectionHeader + 0x2c) + *(int *)(sectionHeader + 24)) - *(int32_t *)(0x24 + sectionHeader));
      i4 = i4 + 1;
    } while (i4 < *(int *)(20 + packfileData));
  }
  return ((uint64_t)u3 + (uint64_t)*(unsigned int *)(packfileData + 20) * 4 + 3) * 0x10 + (uint64_t)u2
  ;
}
}   // namespace ns_hkNativePackfileUtils_getRequiredBufferSize

// @f4 0x14174aaa0  Havok/common/serialize/util/hkNativePackfileUtils.cpp:553
namespace ns_hkNativePackfileUtils_getContentsClassName {
struct Header {
    uint32_t magic0;
    uint32_t magic1;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    int32_t  count;
    uint32_t unk18;
    uint32_t unk1c;
    int32_t  index;
    uint32_t offset;
};

void* hkPackfileHeader_getSectionHeader(void* header, void* arg, uint32_t zero);

void* hkNativePackfileUtils_getContentsClassName(Header* packfileData, int dataSize)
{
    if (packfileData == 0)
        goto fail;
    if (dataSize < 0x40)
        goto fail;
    if (packfileData->magic0 != 0x57e0e057)
        goto fail;
    if (packfileData->magic1 != 0x10c0c010)
        goto fail;

    {
        int count = packfileData->count;
        if (count <= 0)
            goto fail;

        int total = (count + 1) << 6;
        if (dataSize < total)
            goto fail;

        {
            uint8_t* base = (uint8_t*)hkPackfileHeader_getSectionHeader(packfileData, packfileData, 0);

            int64_t index = packfileData->index;
            int64_t entryOffset = index << 6;
            int end = *(int*)(base + entryOffset + 0x14) + packfileData->offset;
            if (end > dataSize)
                goto fail;

            return (uint8_t*)packfileData + end;
        }
    }

fail:
    return 0;
}
}   // namespace ns_hkNativePackfileUtils_getContentsClassName

// @f4 0x14174ab20  Havok/common/serialize/util/hkNativePackfileUtils.cpp:632
namespace ns_hkNativePackfileUtils_getImportsExports {
extern void hkPackfileSectionHeader_getExports(uint64_t, uint64_t, uint64_t);
extern void hkPackfileSectionHeader_getImports(uint64_t, uint64_t, uint64_t);

void hkNativePackfileUtils_getImportsExports(int64_t loadedBuffer,uint64_t expOut,uint64_t impOut)
{
  int64_t value1;
  int index;
  int64_t value3;
  int64_t index2;

  index = 0;
  if (0 < *(int *)(loadedBuffer + 0x20)) {
    index2 = 0;
    do {
      value3 = *(int64_t *)(loadedBuffer + 0x18) + index2;
      value1 = *(int *)(value3 + 0x14) + loadedBuffer;
      hkPackfileSectionHeader_getExports((uint64_t)(value3), (uint64_t)(value1), (uint64_t)(expOut));
      hkPackfileSectionHeader_getImports((uint64_t)(value3), (uint64_t)(value1), (uint64_t)(impOut));
      index = index + 1;
      index2 = index2 + 0x40;
    } while (index < *(int *)(loadedBuffer + 0x20));
  }
  return;
}
}   // namespace ns_hkNativePackfileUtils_getImportsExports

// @f4 0x14174abb0  Havok/common/serialize/util/hkNativePackfileUtils.cpp:578
namespace ns_hkNativePackfileUtils_unload {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* p, int nbytes) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkTypeInfo
{
public:
    void cleanupLoadedObject(void* obj) const;
};


struct ExportedClass
{
    const hkTypeInfo* typeInfo;
    int offset;
    int pad;
};

struct ImportEntry
{
    char pad[0x40];
};

struct PackfileData
{
    int m_status;                           // 0x00
    int pad04;
    hkArray<ExportedClass> m_classes;       // 0x08
    hkArray<ImportEntry> m_imports;         // 0x18
};

namespace hkNativePackfileUtils
{
    void unload(void* buffer, int bufferSize);
}

// src: PC_PDB_2019 0x14174abb0
void hkNativePackfileUtils::unload(void* buffer, int bufferSize)
{
    PackfileData* data = (PackfileData*)buffer;
    data->m_status = 0;
    hkArray<ExportedClass>& classes = data->m_classes;
    for (ExportedClass* it = classes.begin(); it < classes.end(); ++it)
    {
        it->typeInfo->cleanupLoadedObject((char*)buffer + it->offset);
    }
    data->m_imports.clearAndDeallocate();
    data->m_classes.clearAndDeallocate();
}
}   // namespace ns_hkNativePackfileUtils_unload

// @f4 0x14174ac90  Havok/common/serialize/util/hkNativePackfileUtils.cpp:597
namespace ns_hkNativePackfileUtils_unloadInPlace {
typedef int hkInt32;
typedef unsigned int hkUint32;
typedef unsigned __int64 hkUint64;
typedef __int64 hkInt64;

inline void* hkAddByteOffset(void* base, __int64 offset) { return static_cast<char*>(base) + offset; }

class hkTypeInfo {
public:
    void cleanupLoadedObject(void* ptr) const;
};

class hkPackfileSectionHeader {
public:
    int getVirtualFixupsSize() const { return m_exportsOffset - m_virtualFixupsOffset; }

    char m_sectionTag[19];
    char m_nullByte;
    hkInt32 m_absoluteDataStart;
    hkInt32 m_localFixupsOffset;
    hkInt32 m_globalFixupsOffset;
    hkInt32 m_virtualFixupsOffset;
    hkInt32 m_exportsOffset;
    hkInt32 m_importsOffset;
    hkInt32 m_endOffset;
};

class hkPackfileHeader {
public:
    hkPackfileSectionHeader* getSectionHeader(void* baseAddress, int i) const;

    hkInt32 m_magic[2];
    hkInt32 m_userTag;
    hkInt32 m_fileVersion;
    unsigned char m_layoutRules[4];
    hkInt32 m_numSections;
};

class hkNativePackfileUtils {
public:
    static void unloadInPlace(void* buffer, int bufferSize);
};

// src: PC_PDB_2019 0x14174ac90
void hkNativePackfileUtils::unloadInPlace(void* buffer, int bufferSize) {
    hkPackfileHeader* header = static_cast<hkPackfileHeader*>(buffer);
    for (int sectionIndex = 0; sectionIndex < header->m_numSections; ++sectionIndex) {
        hkPackfileSectionHeader* section = header->getSectionHeader(buffer, sectionIndex);
        if (section->getVirtualFixupsSize()) {
            const hkInt32* virtualFixups = static_cast<const hkInt32*>(
                hkAddByteOffset(buffer, section->m_absoluteDataStart + section->m_virtualFixupsOffset));
            for (int i = 0; i < section->getVirtualFixupsSize() / 4; i += 3) {
                const int srcOff = virtualFixups[i];
                if (srcOff == -1) {
                    continue;
                }
                const hkTypeInfo* typeInfo = reinterpret_cast<const hkTypeInfo*>(
                    (static_cast<hkUint64>(static_cast<hkInt64>(virtualFixups[i + 1])) << 32) |
                    static_cast<hkUint32>(virtualFixups[i + 2]));
                if (typeInfo) {
                    typeInfo->cleanupLoadedObject(
                        hkAddByteOffset(hkAddByteOffset(buffer, srcOff), section->m_absoluteDataStart));
                }
            }
        }
    }
}
}   // namespace ns_hkNativePackfileUtils_unloadInPlace

// @f4 0x14174ad70  Havok/common/serialize/util/hkNativePackfileUtils.cpp:151
// src: PC_PDB_2019 0x14174ad70 (declaration types; members are read and written at byte offsets)

extern uint8_t str_Pointer_is_null[];
extern uint8_t str_Missing_packfile_magic_header_Is_this_fr[];
extern uint8_t str_Trying_to_process_a_binary_file_with_a_d[];
extern uint8_t str_Trying_to_process_a_binary_file_with_a_d_2[];
extern uint8_t str_Trying_to_process_a_binary_file_with_a_d_3[];
extern uint8_t str_Trying_to_process_a_binary_file_with_a_d_4[];
extern uint8_t str_Packfile_data_source_needs_to_be_4_byte[];
extern uint8_t str_Packfile_file_format_is_too_old[];
extern uint8_t str_Packfile_contents_are_not_up_to_date[];
extern uint8_t hkStructureLayout_HostLayoutRules;
extern uint8_t hkStructureLayout_HostLayoutRules_m_littleEndian;
extern uint8_t hkStructureLayout_HostLayoutRules_m_reusePaddingOptimization;
extern uint8_t hkStructureLayout_HostLayoutRules_m_emptyBaseClassOptimization;
int32_t hkString_strCmp(uint8_t*, uint8_t*);
uint8_t* hkVersionUtil_getCurrentVersion();
void hkString_memSet(uint8_t*, uint32_t, uint32_t);

uint8_t* hkNativePackfileUtils_validatePackfileHeader(uint8_t* a0, uint8_t* a1, uint8_t* a2)
{
    uint64_t l48[8];
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint8_t* v7;
    uint8_t* v8;
    uint8_t* v9;
    uint8_t* v10;
    uint8_t* v11;
    uint8_t* v12;
    uint8_t* v13;
    uint8_t* v14;
    uint8_t* v15;
    uint8_t* v16;
    uint32_t t0;
    uint8_t t1;
    uint8_t t2;
    uint8_t t3;
    uint8_t t4;
    uint8_t t5;
    uint8_t t6;
    uint8_t t7;
    uint8_t t8;
    uint8_t* currentVersion;
    int32_t strCmp;
    if (((uint64_t)a1 == (uint64_t)0)) {
        if (((uint64_t)a2 != (uint64_t)0)) {
            *(uint64_t*)(a2) = (uint64_t)str_Pointer_is_null;
            v0 = a2;
        } else {
            v0 = 0;
        }
        *(uint32_t*)(a0) = 1;
        return a0;
    } else {
        hkString_memSet(((uint8_t*)l48), ((uint32_t)a1 | 0xffffffffu), 0x40);
        t0 = *(uint32_t*)(a1);
        *(uint32_t*)(l48) = 0x57e0e057;
        *(uint32_t*)((uint8_t*)l48 + 0x4) = 0x10c0c010;
        *(uint8_t*)((uint8_t*)l48 + 0x28) = (uint8_t)0x0;
        *(uint32_t*)((uint8_t*)l48 + 0x38) = 0;
        if ((t0 == 0x57e0e057)) {
            if ((*(uint32_t*)(a1 + 0x4) == 0x10c0c010)) {
                t1 = hkStructureLayout_HostLayoutRules;
                if ((*(uint8_t*)(a1 + 0x10) != (uint8_t)t1)) {
                    if (((uint64_t)a2 != (uint64_t)0)) {
                        *(uint64_t*)(a2) = (uint64_t)str_Trying_to_process_a_binary_file_with_a_d;
                        v1 = a2;
                        v2 = str_Trying_to_process_a_binary_file_with_a_d;
                    } else {
                        v1 = 0;
                        v2 = (uint8_t*)(uint32_t)t1;
                    }
                    *(uint32_t*)(a0) = 1;
                    return a0;
                } else {
                    t2 = hkStructureLayout_HostLayoutRules_m_littleEndian;
                    t3 = *(uint8_t*)(a1 + 0x11);
                    if ((t3 != (uint8_t)t2)) {
                        if (((uint64_t)a2 != (uint64_t)0)) {
                            *(uint64_t*)(a2) = (uint64_t)str_Trying_to_process_a_binary_file_with_a_d_2;
                            v3 = a2;
                            v4 = str_Trying_to_process_a_binary_file_with_a_d_2;
                        } else {
                            v3 = 0;
                            v4 = (uint8_t*)(uint32_t)t2;
                        }
                        *(uint32_t*)(a0) = 1;
                        return a0;
                    } else {
                        t4 = hkStructureLayout_HostLayoutRules_m_reusePaddingOptimization;
                        t5 = *(uint8_t*)(a1 + 0x12);
                        if ((t5 != (uint8_t)t4)) {
                            if (((uint64_t)a2 != (uint64_t)0)) {
                                *(uint64_t*)(a2) = (uint64_t)str_Trying_to_process_a_binary_file_with_a_d_3;
                                v5 = a2;
                                v6 = str_Trying_to_process_a_binary_file_with_a_d_3;
                            } else {
                                v5 = 0;
                                v6 = (uint8_t*)(uint32_t)t4;
                            }
                            *(uint32_t*)(a0) = 1;
                            return a0;
                        } else {
                            t6 = hkStructureLayout_HostLayoutRules_m_emptyBaseClassOptimization;
                            t7 = *(uint8_t*)(a1 + 0x13);
                            if ((t7 != (uint8_t)t6)) {
                                if (((uint64_t)a2 != (uint64_t)0)) {
                                    *(uint64_t*)(a2) = (uint64_t)str_Trying_to_process_a_binary_file_with_a_d_4;
                                    v7 = a2;
                                    v8 = str_Trying_to_process_a_binary_file_with_a_d_4;
                                } else {
                                    v7 = 0;
                                    v8 = (uint8_t*)(uint32_t)t6;
                                }
                                *(uint32_t*)(a0) = 1;
                                return a0;
                            } else {
                                if (((uint8_t)((uint8_t)a1 & (uint8_t)0x3) != (uint8_t)0x0)) {
                                    if (((uint64_t)a2 != (uint64_t)0)) {
                                        *(uint64_t*)(a2) = (uint64_t)str_Packfile_data_source_needs_to_be_4_byte;
                                        v9 = a2;
                                        v10 = str_Packfile_data_source_needs_to_be_4_byte;
                                    } else {
                                        v9 = 0;
                                        v10 = (uint8_t*)(uint32_t)t6;
                                    }
                                    *(uint32_t*)(a0) = 1;
                                    return a0;
                                } else {
                                    t8 = *(uint8_t*)(a1 + 0x28);
                                    if ((t8 == (uint8_t)0xff)) {
                                        if (((uint64_t)a2 != (uint64_t)0)) {
                                            *(uint64_t*)(a2) = (uint64_t)str_Packfile_file_format_is_too_old;
                                            v11 = a2;
                                            v12 = str_Packfile_file_format_is_too_old;
                                        } else {
                                            v11 = 0;
                                            v12 = (uint8_t*)(uint32_t)t6;
                                        }
                                        *(uint32_t*)(a0) = 1;
                                        return a0;
                                    } else {
                                        currentVersion = hkVersionUtil_getCurrentVersion();
                                        strCmp = hkString_strCmp((a1 + 0x28), currentVersion);
                                        if (((uint32_t)strCmp != 0)) {
                                            if (((uint64_t)a2 != (uint64_t)0)) {
                                                *(uint64_t*)(a2) = (uint64_t)str_Packfile_contents_are_not_up_to_date;
                                                v13 = a2;
                                                v14 = str_Packfile_contents_are_not_up_to_date;
                                            } else {
                                                v13 = 0;
                                                v14 = (uint8_t*)strCmp;
                                            }
                                            *(uint32_t*)(a0) = 1;
                                            return a0;
                                        } else {
                                            *(uint32_t*)(a0) = 0;
                                            return a0;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                if (((uint64_t)a2 != (uint64_t)0)) {
                    *(uint64_t*)(a2) = (uint64_t)str_Missing_packfile_magic_header_Is_this_fr;
                    v15 = a2;
                } else {
                    v15 = 0;
                }
                *(uint32_t*)(a0) = 1;
                return a0;
            }
        } else {
            if (((uint64_t)a2 != (uint64_t)0)) {
                *(uint64_t*)(a2) = (uint64_t)str_Missing_packfile_magic_header_Is_this_fr;
                v16 = a2;
            } else {
                v16 = 0;
            }
            *(uint32_t*)(a0) = 1;
            return a0;
        }
    }
}

// @f4 0x14174af40  Havok/common/serialize/util/hkNativePackfileUtils.cpp:199
struct Layout {
    uint8_t unk00[0x13];
    uint8_t flags13;
    int32_t unk14;
    int32_t total;
    int32_t unk1c;
    int32_t unk20;
    int32_t offset24;
    int32_t offset28;
    int32_t offset2c;
};

void hkString_memCpy(void* dest, const void* source, uint32_t size);

void copySection(Layout* source, Layout* dest, int32_t index, uint8_t* base, uint8_t* destBase)
{
    hkString_memCpy(dest, source, 0x13);
    dest->flags13 = source->flags13;
    dest->unk14 = index;
    dest->total = source->total;
    dest->unk1c = source->total;
    dest->unk20 = source->total;
    dest->offset24 = source->total;
    dest->offset28 = source->total - source->offset24 + source->offset28;
    dest->offset2c = source->total - source->offset24 + source->offset2c;

    uint8_t* src = base + source->unk14;
    uint8_t* dst = destBase + index;
    hkString_memCpy(dst, src, source->total);

    hkString_memCpy(dst + dest->offset24, src + source->offset24, source->offset28 - source->offset24);
    hkString_memCpy(dst + dest->offset28, src + source->offset28, source->offset2c - source->offset28);
}

// @f4 0x14174b030  Havok/common/serialize/util/hkNativePackfileUtils.cpp:231
namespace ns_applyLocalFixups {
struct hkPackfileSectionHeader
{
    char pad[0x14];
    int localFixupsOffset;      // 0x14
    int globalFixupsOffset;     // 0x18
    int virtualFixupsOffset;    // 0x1c
};

// src: PC_PDB_2019 0x14174b030
void _applyLocalFixups(const hkPackfileSectionHeader& inSection, int* outSection, int outCurOffset, char* packfileData, char* outBuffer)
{
    char* base = outBuffer + outCurOffset;
    const int* fixups = (const int*)(packfileData + inSection.localFixupsOffset + inSection.globalFixupsOffset);
    for (int i = 0; i < (inSection.virtualFixupsOffset - inSection.globalFixupsOffset) / 4; i += 2)
    {
        int src = fixups[0];
        if (src != -1)
        {
            *(char**)(base + src) = base + fixups[1];
        }
        fixups += 2;
    }
}
}   // namespace ns_applyLocalFixups

// @f4 0x14174b0a0  Havok/common/serialize/util/hkNativePackfileUtils.cpp:253
namespace ns_applyGlobalFixups {
struct hkPackfileSectionHeader
{
    char m_sectionTag[19];
    char m_nullByte;
    int m_absoluteDataStart;
    int m_localFixupsOffset;
    int m_globalFixupsOffset;
    int m_virtualFixupsOffset;
    int m_exportsOffset;
    int m_importsOffset;
    int m_endOffset;

    int getGlobalSize() const { return m_virtualFixupsOffset - m_globalFixupsOffset; }
};

// src: PC_PDB_2019 0x14174b0a0
void _applyGlobalFixups(
    hkPackfileSectionHeader& inSection,
    hkPackfileSectionHeader& outSection,
    char* packfileData,
    char* outBuffer,
    hkPackfileSectionHeader*** outSectionAddresses)
{
    int startOffset = inSection.m_absoluteDataStart + inSection.m_globalFixupsOffset;
    char* dataSection = outBuffer + outSection.m_absoluteDataStart;
    const int* globalFixups = (const int*)(packfileData + startOffset);
    for (int i = 0; i < inSection.getGlobalSize() / (int)sizeof(int); i += 3)
    {
        int srcOff = globalFixups[i];
        if (srcOff == -1)
            continue;
        int dstSec = globalFixups[i + 1];
        hkPackfileSectionHeader* section = (*outSectionAddresses)[dstSec];
        char* value;
        if (section->m_localFixupsOffset != 0)
            value = outBuffer + (section->m_absoluteDataStart + globalFixups[i + 2]);
        else
            value = nullptr;
        *(char**)(dataSection + srcOff) = value;
    }
}
}   // namespace ns_applyGlobalFixups

// @f4 0x14174b150  Havok/common/serialize/util/hkNativePackfileUtils.cpp:279
namespace ns_applyVirtualFixups {
struct hkPackfileSectionHeader {
    char m_sectionTag[19], m_nullByte;
    int m_absoluteDataStart, m_localFixupsOffset, m_globalFixupsOffset;
    int m_virtualFixupsOffset, m_exportsOffset, m_importsOffset, m_endOffset;
    int m_pad[4];
    int numVirtualFixupWords() const { return (m_exportsOffset-m_virtualFixupsOffset)/int(sizeof(int)); }
};
struct hkTypeInfo {
    const char *m_typeName;
};
struct PackfileObjectEntry {
    const hkTypeInfo *type;
    int offset;
};
struct NativePackfileHeader {
    int magic, contentsOffset;
    char sectionsAndClassName[32];
    const hkTypeInfo *contentsType;
};
extern const hkVariant *hkClass_getAttribute(const hkClass *, const char *);
class hkTypeInfoRegistry : public hkReferencedObject {
public:
    virtual void registerTypeInfo();
    virtual const hkTypeInfo *finishLoadedObject(void *,const char *) const;
};
// src: PC_PDB_2019 0x14174b150
void _applyVirtualFixups(const hkPackfileSectionHeader &inSection,
                         const hkPackfileSectionHeader &outSection,
                         const char *packfileData, char *outBuffer,
                         const hkArray<const hkPackfileSectionHeader *> &outSectionAddresses,
                         hkArray<PackfileObjectEntry> *map,
                         const hkTypeInfoRegistry *finishRegistry,
                         const hkClassNameRegistry *classNameRegistry,
                         hkArray<hkVariant> &postFinishObjects) {
    char *data=outBuffer+outSection.m_absoluteDataStart;
    const int *fixups=reinterpret_cast<const int *>(packfileData+ (inSection.m_absoluteDataStart+inSection.m_virtualFixupsOffset));
    NativePackfileHeader *header=reinterpret_cast<NativePackfileHeader *>(outBuffer);
    void *contents=outBuffer+header->contentsOffset;
    for (int i=0; i<inSection.numVirtualFixupWords(); i+=3) {
        int offset=fixups[i];
        if (offset == -1) continue;
        const hkPackfileSectionHeader *section=outSectionAddresses[fixups[i+1]];
        const char *typeName=section->m_localFixupsOffset ? outBuffer+(section->m_absoluteDataStart+fixups[i+2]) : 0;
        void *object=data+offset;
        const hkTypeInfo *type=finishRegistry->finishLoadedObject(object,typeName);
        if (type) {
            if (map) {
                PackfileObjectEntry e={type,outSection.m_absoluteDataStart+offset};
                map->pushBack(e);
                if (object==contents) header->contentsType=type;
            } else {
                int *out=reinterpret_cast<int *>(outBuffer+(outSection.m_absoluteDataStart+outSection.m_virtualFixupsOffset));
                hkUlong address=reinterpret_cast<hkUlong>(type);
                out[i+1]=static_cast<int>(address>>32);
                out[i+2]=static_cast<int>(address);
            }
            if (classNameRegistry) {
                const hkClass *klass=classNameRegistry->getClassByName(type->m_typeName);
                if (klass && hkClass_getAttribute(klass,"hk.PostFinish")) {
                    hkVariant v={object,klass};
                    postFinishObjects.pushBack(v);
                }
            }
        }
    }
}
}   // namespace ns_applyVirtualFixups

// @f4 0x14174b3f0  Havok/common/serialize/util/hkNativePackfileUtils.cpp:646
namespace ns_getImportsExportsInPlace {
struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    int32_t count;
};

struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    int32_t offset;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

Item* hkPackfileHeader_getSectionHeader(Container* container, Container* other, void* unused);
void hkPackfileSectionHeader_getExports(Item* item, void* target, void* arg);
void hkPackfileSectionHeader_getImports(Item* item, void* target, void* arg);

void getImportsExportsInPlace(Container* loadedBuffer, void* expOut, void* impOut)
{
    int i = 0;
    Item* item;
    if (i < loadedBuffer->count)
        item = hkPackfileHeader_getSectionHeader(loadedBuffer, loadedBuffer, 0);
    else
        item = (Item*)i;

    for (; i < loadedBuffer->count; ++i) {
        uint8_t* target = (uint8_t*)loadedBuffer + item->offset;
        hkPackfileSectionHeader_getExports(item, target, expOut);
        hkPackfileSectionHeader_getImports(item, target, impOut);
        ++item;
    }
}
}   // namespace ns_getImportsExportsInPlace

// @f4 0x14174b570  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkPackfileSectionHeader {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14174b570)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkPackfileSectionHeader(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkPackfileSectionHeader

// @f4 0x14174b5c0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkPackfileSectionHeader {
// src: PC_PDB_2019 0x14159bc10 (twin 0x14174b5c0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocator {
    uint64_t f0[2];
    int m_slabSize;
    int f14;
    char* m_cur;
    char* m_end;
    void* m_firstNonLifoEnd;
};

extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* ptr, int size);

void hkDeallocateStack_hkPackfileSectionHeader(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkPackfileSectionHeader

// @f4 0x14174b7e0  Havok/common/serialize/util/hkNativePackfileUtils.cpp:67
namespace ns_LOCALNAMESPACE_hkNativeResource_ctor {
struct hkNativeResource;
struct Object2;

struct hkNativeResource
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
    void* m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};

extern unsigned char LOCALNAMESPACE_hkNativeResource_vftable[];
void hkArray_char_hkContainerHeapAllocator_swap(Object2*, void*, void*, void*);

hkNativeResource* LOCALNAMESPACE_hkNativeResource_ctor(hkNativeResource* apArg1, void* buf, void* contents, void* contentsTypeName)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = LOCALNAMESPACE_hkNativeResource_vftable;
    Object2* sub = (Object2*)&apArg1->m10;
    sub->mc = 0x80000000;
    sub->m0 = 0;
    sub->m8 = 0;
    apArg1->m20 = contents;
    apArg1->m28 = contentsTypeName;
    hkArray_char_hkContainerHeapAllocator_swap(sub, buf, contents, contentsTypeName);
    return apArg1;
}
}   // namespace ns_LOCALNAMESPACE_hkNativeResource_ctor

// @f4 0x14174b850  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkPackfileSectionHeader_hkContainerHeapAllocator_dtor_hkNativePackfileUtils {
// src: PC_PDB_2019 0x140060630 (twin 0x14174b850)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkPackfileSectionHeader_hkContainerHeapAllocator_dtor_hkNativePackfileUtils

// @f4 0x14174b8b0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_LOCALNAMESPACE {
// src: PC_PDB_2019 0x140060630 (twin 0x14174b8b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_LOCALNAMESPACE

// @f4 0x14174b910  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkVariant_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14174b910)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkVariant_hkContainerHeapAllocator_dtor

// @f4 0x14174b970  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkPackfileSectionHeader_hkContainerHeapAllocator_dtor_hkNativePackfileUtils_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174b970)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkPackfileSectionHeader_hkContainerHeapAllocator_dtor_hkNativePackfileUtils_2

// @f4 0x14174bad0
namespace ns_LOCALNAMESPACE_InplaceDataHeader_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];


struct TrackedObjectsArray_Element
{
    uint8_t data[16];
};


template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace LOCALNAMESPACE
{

struct hkTypeInfo;

struct InplaceDataHeader
{
    int m_copy_loaded_flag;
    int m_contentsOffset;
    hkArray<TrackedObjectsArray_Element> m_trackedObjects;
    hkArray<hkPackfileSectionHeader> m_sections;
    hkTypeInfo* m_contentsType;

    ~InplaceDataHeader();
};

// src: PC_PDB_2019 0x14174bad0
InplaceDataHeader::~InplaceDataHeader()
{
    m_sections.clearAndDeallocate();
    m_trackedObjects.clearAndDeallocate();
}

}
}   // namespace ns_LOCALNAMESPACE_InplaceDataHeader_dtor

// @f4 0x14174bb60  Havok/common/serialize/util/hkNativePackfileUtils.cpp:82
namespace ns_LOCALNAMESPACE_hkNativeResource_dtor {

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

namespace hkNativePackfileUtils
{
    void unload(void* buffer, int bufferSize);
}


class hkResource : public hkReferencedObject
{
public:
    virtual ~hkResource() throw() {}
};

template <typename T>
class hkArray
{
public:
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace LOCALNAMESPACE
{
// src: PC_PDB_2019 0x14174bb60
class hkNativeResource : public hkResource
{
public:
    virtual ~hkNativeResource() throw();

    hkArray<char> m_data;           // 0x10
    void* m_contents;               // 0x20
    const char* m_contentsTypeName; // 0x28
};

hkNativeResource::~hkNativeResource() throw()
{
    if (m_contents)
    {
        hkNativePackfileUtils::unload(m_data.m_data, m_data.m_size);
        m_contents = 0;
        m_contentsTypeName = 0;
    }
}
}
}   // namespace ns_LOCALNAMESPACE_hkNativeResource_dtor

// @f4 0x14174bc10  Havok/common/serialize/resource/hkResource.h:20
namespace ns_hkResource_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkResource_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkResource_operator_new

// @f4 0x14174bc40  Havok/common/serialize/resource/hkResource.h:20
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkResource_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14174bce0
void operator_delete_BGSAIWorldLocation(void*);
void LOCALNAMESPACE_InplaceDataHeader_dtor(void*, int);

void* LOCALNAMESPACE_InplaceDataHeader_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    LOCALNAMESPACE_InplaceDataHeader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}

// @f4 0x14174bd10
namespace ns_LOCALNAMESPACE_hkNativeResource_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void LOCALNAMESPACE_hkNativeResource_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    LOCALNAMESPACE_hkNativeResource_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_LOCALNAMESPACE_hkNativeResource_scalar_deleting_dtor

// @f4 0x14174bd70
namespace ns_hkResource_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkResource_scalar_deleting_dtor

// @f4 0x14174bdd0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkPackfileSectionHeader_clearAndDeallocate_hkNativePackfileUtils {
// addr: 0x14174bdd0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkPackfileSectionHeader_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkPackfileSectionHeader_clearAndDeallocate_hkNativePackfileUtils

// @f4 0x14174be30  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_LOCALNAMESPACE {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14174be30)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_LOCALNAMESPACE

// @f4 0x14174be90  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkVariant_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14174be90)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkVariant_clearAndDeallocate

// @f4 0x14174bef0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkPackfileSectionHeader_clearAndDeallocate_hkNativePackfileUtils_2 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14174bef0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkPackfileSectionHeader_clearAndDeallocate_hkNativePackfileUtils_2

// @f4 0x14174bf50  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkPackfileSectionHeader_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkPackfileSectionHeader;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x14174bf50
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkPackfileSectionHeader*>::_pushBack(hkMemoryAllocator& alloc, hkPackfileSectionHeader* const& t);
}   // namespace ns_hkArrayBase_hkPackfileSectionHeader_pushBack

// @f4 0x14174bfa0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_LOCALNAMESPACE_TrackedObjectsArray_Element_pushBack {
struct UShortArray;

struct TrackedObjectsArray_Element
{
    uint64_t m_typeInfo;
    uint64_t unk08;
};

struct TwoQwordEntryArray
{
    TrackedObjectsArray_Element* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,UShortArray*,uint32_t);

void hkArrayBase_LOCALNAMESPACE_TrackedObjectsArray_Element_pushBack(TwoQwordEntryArray* array, void* alloc, const TrackedObjectsArray_Element* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (UShortArray*)array, 0x10);

    TrackedObjectsArray_Element* slot = array->data + array->size;
    if (slot != 0)
        *slot = *t;

    array->size++;
}
}   // namespace ns_hkArrayBase_LOCALNAMESPACE_TrackedObjectsArray_Element_pushBack

// @f4 0x14174c000  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkVariant_pushBack {
// addr: 0x14174c000
// src: reasoned name -- Havok array push-back for a 16-byte element type


// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVariant
{
    uint64_t m_object;
    uint64_t m_class;
};

struct hkArray
{
    hkVariant* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

void hkArrayBase_hkVariant_pushBack(hkArray* array, hkMemoryAllocator& alloc, const hkVariant* t)
{
    if (array->size == (int32_t)(array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, sizeof(hkVariant));

    hkVariant* slot = array->data + array->size;
    if (slot != 0)
        *slot = *t;

    array->size++;
}
}   // namespace ns_hkArrayBase_hkVariant_pushBack

// @f4 0x14174c070  Havok/common/serialize/util/hkNativePackfileUtils.cpp:72
namespace ns_LOCALNAMESPACE_hkNativeResource_callDestructors {
struct hkNativeResource;

struct hkNativeResource
{
    uint8_t pad0[0x10];
    void* m_data_m_data; // +0x10
    int m_data_m_size; // +0x18
    uint8_t pad1c[0x4];
    void* m_contents; // +0x20
    void* m_contentsTypeName; // +0x28
};

void hkNativePackfileUtils_unload(void*, int);

void LOCALNAMESPACE_hkNativeResource_callDestructors(hkNativeResource* apArg1)
{
    if (apArg1->m_contents != 0)
    {
        hkNativePackfileUtils_unload(apArg1->m_data_m_data, apArg1->m_data_m_size);
        apArg1->m_contents = 0;
        apArg1->m_contentsTypeName = 0;
    }
}
}   // namespace ns_LOCALNAMESPACE_hkNativeResource_callDestructors

// @f4 0x14174c0a0  Havok/common/serialize/resource/hkResource.h:58

// A plain resource has no destructors to run.
// src: PC_PDB_2019 0x14174c0a0
void hkResource::callDestructors()
{
}

// @f4 0x14174c0b0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkPackfileSectionHeader_clear_hkNativePackfileUtils {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_hkPackfileSectionHeader_clear_hkNativePackfileUtils(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_hkPackfileSectionHeader_clear_hkNativePackfileUtils

// @f4 0x14174c0c0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_LOCALNAMESPACE_TrackedObjectsArray_Element_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_LOCALNAMESPACE_TrackedObjectsArray_Element_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_LOCALNAMESPACE_TrackedObjectsArray_Element_clear

// @f4 0x14174c0d0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkVariant_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_hkVariant_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_hkVariant_clear

// @f4 0x14174c0e0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkPackfileSectionHeader_clear_hkNativePackfileUtils_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_hkPackfileSectionHeader_clear_hkNativePackfileUtils_2(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_hkPackfileSectionHeader_clear_hkNativePackfileUtils_2

// @f4 0x14174c0f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkPackfileSectionHeader_hkContainerHeapAllocator_hkNativePackfileUtils {
// src: PC_PDB_2019 0x140060630 (twin 0x14174c0f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkPackfileSectionHeader_hkContainerHeapAllocator_hkNativePackfileUtils

// @f4 0x14174c150  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_LOCALNAMESPACE {
// src: PC_PDB_2019 0x140060630 (twin 0x14174c150)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_LOCALNAMESPACE

// @f4 0x14174c1b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkVariant_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x14174c1b0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkVariant_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x14174c210  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkPackfileSectionHeader_hkContainerHeapAllocator_hkNativePackfileUtils_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x14174c210)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkPackfileSectionHeader_hkContainerHeapAllocator_hkNativePackfileUtils_2

// @f4 0x14174c2c0  Havok/common/serialize/util/hkNativePackfileUtils.cpp:91
namespace ns_LOCALNAMESPACE_hkNativeResource_getContentsPointer {
struct GlobalObject;

struct Item;

struct hkClassNameRegistry {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getName();
    virtual Item* getClassByName(void* arg);
};

struct hkBuiltinTypeRegistry {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getTypeInfoRegistry();
    virtual hkClassNameRegistry* getClassNameRegistry();
};

struct hkNativeResource {
    uint8_t unk00[0x20];
    void* m_contents;
    void* m_contentsTypeName;
};

struct Context {
    uint8_t unk00;
};

extern GlobalObject* hkSingleton_hkBuiltinTypeRegistry_s_instance;

uint8_t* hkClass_isSuperClass(Item* first, Context* context, Item* second);

void* LOCALNAMESPACE_hkNativeResource_getContentsPointer(hkNativeResource* source, void* arg)
{
    if (arg != 0)
    {
        hkClassNameRegistry* resolver = (*reinterpret_cast<hkBuiltinTypeRegistry**>(&hkSingleton_hkBuiltinTypeRegistry_s_instance))->getClassNameRegistry();
        Item* firstItem = resolver->getClassByName(source->m_contentsTypeName);
        Item* secondItem = resolver->getClassByName(arg);
        if (firstItem != 0 && secondItem != 0)
        {
            Context context;
            if (*hkClass_isSuperClass(secondItem, &context, firstItem) == 0)
                return 0;
        }
    }
    return source->m_contents;
}
}   // namespace ns_LOCALNAMESPACE_hkNativeResource_getContentsPointer

// @f4 0x14174c360  Havok/common/serialize/util/hkNativePackfileUtils.cpp:115
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t LOCALNAMESPACE_hkNativeResource_getContentsTypeName(Word28Holder* object)
{
    return object->unk28;
}

// @f4 0x14174c370  Havok/common/serialize/packfile/binary/hkPackfileSectionHeader.h:66
namespace ns_hkPackfileSectionHeader_getExportsSize {
struct hkPackfileSectionHeader
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int m_absoluteDataStart;
    unsigned int m_localFixupsOffset;
    unsigned int m_globalFixupsOffset;
    unsigned int m_virtualFixupsOffset;
    unsigned int m_exportsOffset;
    unsigned int m_importsOffset;
    unsigned int getExportsSize() const;
};
unsigned int hkPackfileSectionHeader::getExportsSize() const
{
    return m_importsOffset - m_exportsOffset;
}
}   // namespace ns_hkPackfileSectionHeader_getExportsSize

// @f4 0x14174c380  Havok/common/serialize/packfile/binary/hkPackfileSectionHeader.h:61
namespace ns_hkPackfileSectionHeader_getFinishSize {
struct hkPackfileSectionHeader
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int m_absoluteDataStart;
    unsigned int m_localFixupsOffset;
    unsigned int m_globalFixupsOffset;
    unsigned int m_virtualFixupsOffset;
    unsigned int m_exportsOffset;
    unsigned int getFinishSize() const;
};
unsigned int hkPackfileSectionHeader::getFinishSize() const
{
    return m_exportsOffset - m_virtualFixupsOffset;
}
}   // namespace ns_hkPackfileSectionHeader_getFinishSize

// @f4 0x14174c390  Havok/common/serialize/packfile/binary/hkPackfileSectionHeader.h:56
namespace ns_hkPackfileSectionHeader_getGlobalSize {
struct hkPackfileSectionHeader
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int m_absoluteDataStart;
    unsigned int m_localFixupsOffset;
    unsigned int m_globalFixupsOffset;
    unsigned int m_virtualFixupsOffset;
    unsigned int getGlobalSize() const;
};
unsigned int hkPackfileSectionHeader::getGlobalSize() const
{
    return m_virtualFixupsOffset - m_globalFixupsOffset;
}
}   // namespace ns_hkPackfileSectionHeader_getGlobalSize

// @f4 0x14174c3a0  Havok/common/serialize/util/hkNativePackfileUtils.cpp:111
namespace ns_LOCALNAMESPACE_hkNativeResource_getImportsExports {
struct hkNativeResource;

struct hkNativeResource
{
    uint8_t pad0[0x10];
    void* m_data_m_data; // +0x10
};

void hkNativePackfileUtils_getImportsExports(void*, void*, void*);

void LOCALNAMESPACE_hkNativeResource_getImportsExports(hkNativeResource* apArg1, void* impOut, void* expOut)
{
    hkNativePackfileUtils_getImportsExports(apArg1->m_data_m_data, expOut, impOut);
}
}   // namespace ns_LOCALNAMESPACE_hkNativeResource_getImportsExports

// @f4 0x14174c3c0  Havok/common/serialize/packfile/binary/hkPackfileSectionHeader.h:71
namespace ns_hkPackfileSectionHeader_getImportsSize {
struct hkPackfileSectionHeader
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int m_absoluteDataStart;
    unsigned int m_localFixupsOffset;
    unsigned int m_globalFixupsOffset;
    unsigned int m_virtualFixupsOffset;
    unsigned int m_exportsOffset;
    unsigned int m_importsOffset;
    unsigned int m_endOffset;
    unsigned int getImportsSize() const;
};
unsigned int hkPackfileSectionHeader::getImportsSize() const
{
    return m_endOffset - m_importsOffset;
}
}   // namespace ns_hkPackfileSectionHeader_getImportsSize

// @f4 0x14174c3d0  Havok/common/serialize/packfile/binary/hkPackfileSectionHeader.h:51

int hkPackfileSectionHeader_getLocalSize(const hkPackfileSectionHeader* header)
{
    return header->m_globalFixupsOffset - header->m_localFixupsOffset;
}

// @f4 0x14174c3e0  Havok/common/serialize/util/hkNativePackfileUtils.cpp:87
const char* LOCALNAMESPACE_hkNativeResource_getName()
{
    return "hkNativeResource";
}

// @f4 0x14174c3f0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkVariant_getSize {
// src: PC_PDB_2019 0x14174c3f0  int hkArrayBase<hkPackfileSectionHeader>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkVariant_getSize

// @f4 0x14174c400  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkPackfileSectionHeader_getSize {
// src: PC_PDB_2019 0x14174c400  int hkArrayBase<hkPackfileSectionHeader>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkPackfileSectionHeader_getSize

// @f4 0x14174c410  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkPackfileSectionHeader_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkPackfileSectionHeader_hkContainerHeapAllocator_pushBack

// @f4 0x14174c470  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_LOCALNAMESPACE {
struct UShortArray;

struct TrackedObjectsArray_Element
{
    uint64_t m_typeInfo;
    uint64_t unk08;
};

struct TwoQwordEntryArray
{
    TrackedObjectsArray_Element* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,UShortArray*,uint32_t);

void hkArray_pushBack_LOCALNAMESPACE(TwoQwordEntryArray* array, const TrackedObjectsArray_Element* e)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (UShortArray*)array, 0x10);

    TrackedObjectsArray_Element* slot = array->data + array->size;
    if (slot != 0)
        *slot = *e;

    array->size++;
}
}   // namespace ns_hkArray_pushBack_LOCALNAMESPACE

// @f4 0x14174c4d0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkVariant_hkContainerHeapAllocator_pushBack {
struct hkVariant
{
    uint64_t m_object;
    uint64_t m_class;
};

struct Array
{
    hkVariant* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void hkArray_hkVariant_hkContainerHeapAllocator_pushBack(Array* array, const hkVariant* e)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(hkVariant));
    hkVariant* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->m_object = e->m_object;
        entry->m_class = e->m_class;
    }
    array->count++;
}
}   // namespace ns_hkArray_hkVariant_hkContainerHeapAllocator_pushBack

// @f4 0x14174c530  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_char_hkContainerHeapAllocator_setSize_hkNativePackfileUtils {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[1];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14174c530
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_setSize_hkNativePackfileUtils

// @f4 0x14174c590  Havok/common/base/container/array/hkarray.inl:590
namespace ns_hkArray_char_hkContainerHeapAllocator_swap {
void hkArray_char_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *self;
  *self = *a;
  *a = value2;
  value1 = *(uint32_t *)(self + 1);
  *(uint32_t *)(self + 1) = *(uint32_t *)(a + 1);
  *(uint32_t *)(a + 1) = value1;
  value1 = *(uint32_t *)((int64_t)self + 0xc);
  *(uint32_t *)((int64_t)self + 0xc) = *(uint32_t *)((int64_t)a + 0xc);
  *(uint32_t *)((int64_t)a + 0xc) = value1;
  return;
}
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_swap

// @f4 0x14174c5c0  Havok/common/base/container/localarray/hklocalarray.h:48
namespace ns_hkLocalArray_hkPackfileSectionHeader_wasReallocated {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkLocalArray_hkPackfileSectionHeader_wasReallocated(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m10 != apArg1->m0);
    return apArg2;
}
}   // namespace ns_hkLocalArray_hkPackfileSectionHeader_wasReallocated
