// src/f4staging/f4blk_1427c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1427c9620
namespace f4m_1427c9620 {
namespace Json {
class Value {
public:
    bool isMember(const char* key) const;
    const Value& operator[](const char* key) const;
    const char* asCString() const;
};
}

class BSShaderProperty {
public:
    enum TextureTypeEnum {
        kTextureType_Diffuse = 0
    };
};

class BSShaderTextureSet {
public:
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void V10() = 0;
    virtual void V11() = 0;
    virtual void V12() = 0;
    virtual void V13() = 0;
    virtual void V14() = 0;
    virtual void V15() = 0;
    virtual void V16() = 0;
    virtual void V17() = 0;
    virtual void V18() = 0;
    virtual void V19() = 0;
    virtual void V20() = 0;
    virtual void V21() = 0;
    virtual void V22() = 0;
    virtual void V23() = 0;
    virtual void V24() = 0;
    virtual void V25() = 0;
    virtual void V26() = 0;
    virtual void V27() = 0;
    virtual void V28() = 0;
    virtual void V29() = 0;
    virtual void V30() = 0;
    virtual void V31() = 0;
    virtual void V32() = 0;
    virtual void V33() = 0;
    virtual void V34() = 0;
    virtual void V35() = 0;
    virtual void V36() = 0;
    virtual void V37() = 0;
    virtual void V38() = 0;
    virtual void V39() = 0;
    virtual void V40() = 0;
    virtual void V41() = 0;
    virtual void V42() = 0;
    virtual void V43() = 0;
    virtual void SetTextureFilename(BSShaderProperty::TextureTypeEnum aeType, const char* apFilename) = 0;
};

// src: PC_PDB_2019 0x1427c9620
void LoadJSONTexture(
    const char* apFieldName,
    BSShaderProperty::TextureTypeEnum aeType,
    const Json::Value& arRoot,
    BSShaderTextureSet* aspTextureSet) {
    if (arRoot.isMember(apFieldName)) {
        const char* pPath = arRoot[apFieldName].asCString();
        if (pPath && *pPath != '\0') {
            if (*pPath == '\\' || *pPath == '/') {
                ++pPath;
            }
            char tempPath[260];
            char* pDst = tempPath;
            while (*pPath != '\0') {
                if (*pPath == '\\' && pPath[1] == '\\') {
                    *pDst++ = '\\';
                    pPath += 2;
                } else {
                    *pDst++ = *pPath++;
                }
            }
            *pDst = '\0';
            aspTextureSet->SetTextureFilename(aeType, tempPath);
        } else {
            aspTextureSet->SetTextureFilename(aeType, "");
        }
    }
}
}   // namespace f4m_1427c9620

// @f4 0x1427c9700
namespace f4m_1427c9700 {
// Heap string: text pointer and lengths.
struct PathString
{
    char* text;
    uint16_t length;
    uint16_t capacity;

    void FUN_141b41ca0();                             // empty string
    uint32_t FUN_141b42170() const;                   // length
    const char* FUN_141b41fe0() const;                // text
    void FUN_141b41e70(const char* other);            // assign text
    void FUN_141b41ed0(const PathString& other);      // assign string
};

struct PathUtility
{
    PathString FUN_1427c9700(const PathString& path);
};

// Returns the path without a leading slash or backslash.
PathString PathUtility::FUN_1427c9700(const PathString& path)
{
    PathString result;
    result.FUN_141b41ca0();
    if (path.FUN_141b42170() && (path.FUN_141b41fe0()[0] == '\\' || path.FUN_141b41fe0()[0] == '/'))
        result.FUN_141b41e70(path.FUN_141b41fe0() + 1);
    else
        result.FUN_141b41ed0(path);
    return result;
}
}   // namespace f4m_1427c9700

// @f4 0x1427c9780
namespace f4m_1427c9780 {
void FUN_1427c9700(int, void*, void*);

void* FUN_1427c9780(void* apArg1, void* apArg2)
{
    FUN_1427c9700(0, apArg1, apArg2);
    return apArg1;
}
}   // namespace f4m_1427c9780

// @f4 0x1427c97c0
namespace f4m_1427c97c0 {
// src: PC_PDB_2019 operator() of the lambda in BSShaderData::ApplyMaterials (bsshaderdata.cpp:2610)
struct BSShaderData {
    static void LoadAndApplyMaterialData(void*, void*);
};

int FUN_1427c97c0(void* apArg1, void* apArg2)
{
    BSShaderData::LoadAndApplyMaterialData(apArg2, apArg2);
    return 0;
}
}   // namespace f4m_1427c97c0

// @f4 0x1427c97e0
namespace f4m_1427c97e0 {
// src: PC_PDB_2019 cdecl helper of the lambda in BSShaderData::ApplyMaterials (bsshaderdata.cpp:2613)
struct BSShaderData {
    static void LoadAndApplyMaterialData();
};

int FUN_1427c97e0()
{
    BSShaderData::LoadAndApplyMaterialData();
    return 0;
}
}   // namespace f4m_1427c97e0

// @f4 0x1427c9820
namespace f4m_1427c9820 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1427c9820(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1427c9820

// @f4 0x1427c98a0
namespace f4m_1427c98a0 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1427c98a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1427c98a0

// @f4 0x1427c9930
namespace f4m_1427c9930 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1427c9930(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1427c9930

// @f4 0x1427c9950
namespace f4m_1427c9950 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_1427c9950(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1427c9950

// @f4 0x1427c99a0
namespace f4m_1427c99a0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_1427c99a0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1427c99a0

// @f4 0x1427c99c0
namespace f4m_1427c99c0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458cf070;

void FUN_140109b50(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_1427c99c0(void* item)
{
    FUN_140109b50(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_1427c99c0

// @f4 0x1427c99f0
namespace f4m_1427c99f0 {
struct MaterialReader {
  const uint8_t *begin;
  const uint8_t *end;
  const uint8_t *cursor;
};

struct MaterialColor {
  float red, green, blue;
};

// src: the lighting material reader uses this routine to deserialize its
// specular RGB color.
MaterialReader &ReadMaterialColor(MaterialReader &reader,
                                  MaterialColor &color) {
  uint8_t *destination = reinterpret_cast<uint8_t *>(&color);
  for (uint32_t i = 0; i < sizeof(color); ++i) {
    *destination++ = *reader.cursor;
    ++reader.cursor;
  }
  return reader;
}
}   // namespace f4m_1427c99f0

// @f4 0x1427c9a70
namespace f4m_1427c9a70 {
struct FUN_1427c9a70_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;
};

extern "C" void* FUN_1427c9a70(FUN_1427c9a70_Struct* self, uint8_t* out)
{
    out[0] = *self->cursor;
    ++self->cursor;
    out[1] = *self->cursor;
    ++self->cursor;
    out[2] = *self->cursor;
    ++self->cursor;
    out[3] = *self->cursor;
    ++self->cursor;
    return self;
}
}   // namespace f4m_1427c9a70

// @f4 0x1427c9ac0
namespace f4m_1427c9ac0 {
// Stand-in for the byte-stream reader object. The read cursor lives at offset 0x10.
struct ByteStreamReader {
    uint64_t reserved00;
    uint64_t reserved08;
    uint8_t* cursor;
};

// Read four consecutive bytes from the stream into dst, advancing the cursor.
// src: reasoned name - byte-wise 4-byte read from a stream cursor
ByteStreamReader* ReadStreamBytes4(ByteStreamReader* self, uint8_t* dst)
{
    dst[0] = *self->cursor;
    ++self->cursor;
    dst[1] = *self->cursor;
    ++self->cursor;
    dst[2] = *self->cursor;
    ++self->cursor;
    dst[3] = *self->cursor;
    ++self->cursor;
    return self;
}
}   // namespace f4m_1427c9ac0

// @f4 0x1427c9b10
namespace f4m_1427c9b10 {
// Reasoned: a byte writer (write position at 0x10); appends one byte and returns itself.
struct FUN_1427c9b10_Writer
{
    FUN_1427c9b10_Writer& FUN_1427c9b10(char c);

    uint8_t unk00[0x10];
    char*   cursor; // 0x10
};

FUN_1427c9b10_Writer& FUN_1427c9b10_Writer::FUN_1427c9b10(char c)
{
    *cursor = c;
    ++cursor;
    return *this;
}
}   // namespace f4m_1427c9b10

// @f4 0x1427c9b20
namespace f4m_1427c9b20 {
struct FUN_1405c4340_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" FUN_1405c4340_Struct* FUN_1427c9b20(FUN_1405c4340_Struct* self, const uint8_t* src)
{
    const uint8_t* p = src + 2;
    uint64_t count = 2;
    do
    {
        self->unk10[0] = p[-2];
        ++self->unk10;
        self->unk10[0] = p[-1];
        ++self->unk10;
        self->unk10[0] = p[0];
        ++self->unk10;
        self->unk10[0] = p[1];
        ++self->unk10;
        self->unk10[0] = p[2];
        ++self->unk10;
        self->unk10[0] = p[3];
        ++self->unk10;
        p += 6;
        --count;
    } while (count != 0);
    return self;
}
}   // namespace f4m_1427c9b20

// @f4 0x1427c9ba0
namespace f4m_1427c9ba0 {
struct ByteWriter_1427c9ba0
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;   
};

ByteWriter_1427c9ba0* FUN_1427c9ba0(ByteWriter_1427c9ba0* writer, uint32_t value)
{
    uint8_t* bytes = (uint8_t*)&value;
    *writer->cursor++ = bytes[0];
    *writer->cursor++ = bytes[1];
    *writer->cursor++ = bytes[2];
    *writer->cursor++ = bytes[3];
    return writer;
}
}   // namespace f4m_1427c9ba0

// @f4 0x1427c9be0
namespace f4m_1427c9be0 {
struct ByteWriter
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;   
};

ByteWriter* FUN_1427c9be0(ByteWriter* writer, uint32_t value)
{
    uint8_t* bytes = (uint8_t*)&value;
    *writer->cursor++ = bytes[0];
    *writer->cursor++ = bytes[1];
    *writer->cursor++ = bytes[2];
    *writer->cursor++ = bytes[3];
    return writer;
}
}   // namespace f4m_1427c9be0

// @f4 0x1427c9c20
namespace f4m_1427c9c20 {
// src: PC_PDB_2019 BSVisit::TraverseScenegraphGeometries<lambda>(NiAVObject*, const lambda&) (bsnodevisitation.h:165)
// The instantiation for the lambda in BSShaderData::ApplyMaterials: loads and applies the material of each geometry
// and visits each child of a node.
struct Node_1427c9c20;
struct Leaf_1427c9c20;

class Object_1427c9c20 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_1427c9c20* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf_1427c9c20* unk40();
};

struct Node_1427c9c20 {
    uint8_t unk00[0x128];
    Object_1427c9c20** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

struct BSShaderData {
    static int LoadAndApplyMaterialData(Leaf_1427c9c20* leaf);
};

namespace BSVisit {
int TraverseScenegraphGeometries(Object_1427c9c20* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1427c9c20* leaf = object->unk40()) {
            BSShaderData::LoadAndApplyMaterialData(leaf);
        } else if (Node_1427c9c20* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1427c9c20* child = node->children[i];
                result = TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace BSVisit
}   // namespace f4m_1427c9c20

// @f4 0x1427c9ce0
namespace f4m_1427c9ce0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1427c9ce0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1427c9ce0

// @f4 0x1427c9d00
namespace f4m_1427c9d00 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1427c9d00: construct the array allocator and base, then return it.
void* FUN_1427c9d00(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427c9d00

// @f4 0x1427c9d20
namespace f4m_1427c9d20 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1427c9d20: construct the array allocator and base, then return it.
void* FUN_1427c9d20(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427c9d20

// @f4 0x1427c9d40
namespace f4m_1427c9d40 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1427c9d40: construct the array allocator and base, then return it.
void* FUN_1427c9d40(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427c9d40

// @f4 0x1427c9d60
namespace f4m_1427c9d60 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1427c9d60: construct the array allocator and base, then return it.
void* FUN_1427c9d60(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427c9d60

// @f4 0x1427c9d80
namespace f4m_1427c9d80 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_142825a00(ConstructedObject* object);

extern const char DAT_143084598;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1427c9d80(ConstructedObject* object)
{
    FUN_142825a00(object);
    object->vtable = &DAT_143084598;
    return object;
}
}   // namespace f4m_1427c9d80

// @f4 0x1427c9dd0
namespace f4m_1427c9dd0 {
struct StringPoolEntry;
struct MaterialPath {
  StringPoolEntry *entry;
};
MaterialPath *FUN_141b41d40(MaterialPath *, const char *);
void FUN_141b41e60(MaterialPath *);
MaterialPath *FUN_141b41fc0(MaterialPath *destination, MaterialPath *source);
struct MaterialReader {
  const uint8_t *begin;
  const uint8_t *end;
  const uint8_t *cursor;
};

// src: used to read the root material path from a length-prefixed material
// stream.
MaterialReader &ReadMaterialPath(MaterialReader &reader, MaterialPath &path) {
  uint32_t length;
  uint8_t *bytes = reinterpret_cast<uint8_t *>(&length);
  for (size_t i = 0; i < sizeof(length); ++i) {
    *bytes++ = *reader.cursor;
    ++reader.cursor;
  }
  if (length) {
    {
      MaterialPath temporary;
      MaterialPath *decoded = FUN_141b41d40(
          &temporary, reinterpret_cast<const char *>(reader.cursor));
      FUN_141b41fc0(&path, decoded);
      FUN_141b41e60(&temporary);
    }
    reader.cursor += length;
  }
  return reader;
}
}   // namespace f4m_1427c9dd0

// @f4 0x1427c9e60
namespace f4m_1427c9e60 {
// src: PC_PDB_2019 0x1427c9e60
// Writes a fixed string to the stream as a 32-bit length (including the terminator)
// followed by the characters and their terminating zero.

namespace BSStreamer
{
    class ScrapAllocator
    {
    };

    template <class Allocator>
    class BaseT
    {
    public:
        BaseT& operator<<(const BSFixedString& arString);

        void WriteBytes(const void* apSource, unsigned int auiCount)
        {
            const char* source = static_cast<const char*>(apSource);
            for (unsigned int i = 0; i < auiCount; ++i)
            {
                *pCursor = source[i];
                ++pCursor;
            }
        }

        char* pStart;
        char* pEnd;
        char* pCursor;
    };

    template <>
    BaseT<ScrapAllocator>& BaseT<ScrapAllocator>::operator<<(const BSFixedString& arString)
    {
        unsigned int uilen = arString.QLength() + 1;
        const char* text = arString.QString();
        WriteBytes(&uilen, sizeof(uilen));
        WriteBytes(text, uilen);
        return *this;
    }
}
}   // namespace f4m_1427c9e60

// @f4 0x1427c9f70
namespace f4m_1427c9f70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142825b50(void*, int);

void* FUN_1427c9f70(void* apArg1, int apArg2)
{
    FUN_142825b50(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1427c9f70

// @f4 0x1427c9ff0
namespace f4m_1427c9ff0 {
class BSLightingShaderMaterial;

int FUN_1427c9ff0(const BSLightingShaderMaterial*)
{
    return 0;
}
}   // namespace f4m_1427c9ff0
