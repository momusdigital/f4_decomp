// Functions of shared/tesforms/world/TESLand in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <xmmintrin.h>
#include "TESForm.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <new>
#include "shared/FormFactoryBase.h"
#include "shared/TESChildCell.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/IOTask.h"
#include "NiObject.h"
#include "shared/QueuedFile.h"
#include "NiPointer.h"
#include "hknpCollisionTypes.h"
#include "shared/TESDataHandler.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCamera.h"
#include "types/COORD_DATA.h"
#include "types/TESObjectCELL.h"
#include "types/OBJ_LAND.h"
#include "types/NiProperty.h"
#include "types/BSTriShape.h"
#include "types/NiNode.h"
#include "types/TESLandTexture.h"
#include "types/FORM.h"
#include "types/FORM_GROUP.h"
#include "types/CHAR_NORM.h"
#include "types/hknpBSMaterial.h"

// @f4 0x14039ef40  shared/tesforms/world/TESLand.cpp:6090
namespace ns_TESObjectLAND_OutputToFile {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const float real_c5000000;
extern const float pXOffsetBLOCK[];
extern const float pYOffsetBLOCK[];

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};


template <class Char, int Capacity, class Policy>
class BSStringT {
public:
    BSStringT() : text(nullptr), stringLength(0), capacity(0) {}

    bool Set(const Char* value, size_t length);
    Char* data() const { return text; }

    const Char* c_str() const { return text ? text : ""; }
    unsigned int length() const
    {
        return stringLength == 0xffff ? static_cast<unsigned int>(strlen(text)) : stringLength;
    }

private:
    Char* text;
    uint16_t stringLength;
    uint16_t capacity;
};

class BSString : public BSStringT<char, -1, DynamicMemoryManagementPol> {};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int64_t offset) = 0;
    virtual uint64_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo& info);

    size_t Write(const void* buffer, size_t size)
    {
        const size_t count = DoWrite(buffer, size);
        position += count;
        return count;
    }

protected:
    virtual size_t DoRead(void* buffer, size_t size) = 0;
    virtual size_t DoWrite(const void* buffer, size_t size) = 0;

private:
    size_t position;
};

class NiFile : public NiBinaryStream {
public:
    enum OpenMode { kReadOnly, kWriteOnly, kAppend };
    operator bool() const override;
    void Seek(int64_t offset) override;
    virtual void Seek(int64_t offset, int origin);
    virtual size_t GetFileSize() const;

protected:
    size_t DoRead(void* buffer, size_t size) override;
    size_t DoWrite(const void* buffer, size_t size) override;

private:
    unsigned char fileState[0x160];
};

class BSFile : public NiFile {
public:
    BSFile(const char* fileName, OpenMode mode, size_t bufferSize, bool useArchive);
    ~BSFile() override;
    void Close();

private:
    unsigned char archiveState[0x40];
};

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void FormSlot01();
    virtual void FormSlot02();
    virtual void FormSlot03();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void FormSlot06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void FormSlot09();
    virtual void FormSlot10();
    virtual void FormSlot11();
    virtual void FormSlot12();
    virtual void FormSlot13();
    virtual void FormSlot14();
    virtual void FormSlot15();
    virtual void FormSlot16();
    virtual void FormSlot17();
    virtual void FormSlot18();
    virtual void FormSlot19();
    virtual void FormSlot20();
    virtual void FormSlot21();
    virtual void FormSlot22();
    virtual void FormSlot23();
    virtual void FormSlot24();
    virtual void FormSlot25();
    virtual void GetFormDetailedString(char* buffer, unsigned int capacity) const;
    virtual void FormSlot27();
    virtual void FormSlot28();
    virtual void FormSlot29();
    virtual void FormSlot30();
    virtual void FormSlot31();
    virtual void FormSlot32();
    virtual void FormSlot33();
    virtual void FormSlot34();
    virtual void FormSlot35();
    virtual void FormSlot36();
    virtual void FormSlot37();
    virtual void FormSlot38();
    virtual void FormSlot39();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void FormSlot42();
    virtual void FormSlot43();
    virtual void FormSlot44();
    virtual void FormSlot45();
    virtual void FormSlot46();
    virtual void FormSlot47();
    virtual void FormSlot48();
    virtual void FormSlot49();
    virtual void FormSlot50();
    virtual void FormSlot51();
    virtual void FormSlot52();
    virtual void FormSlot53();
    virtual void FormSlot54();
    virtual void FormSlot55();
    virtual void FormSlot56();
    virtual void FormSlot57();
    virtual const char* GetFormEditorID() const;

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESWorldSpace : public TESForm {
public:
    float GetDefaultLandHeight();
};

class TESObjectCELL : public TESForm {
public:
    int GetDataX() const;
    int GetDataY() const;
    TESWorldSpace* GetWorldSpace() const { return (cellFlags & 1) ? nullptr : worldSpace; }

private:
    uint8_t cellComponents[0x20];
    uint16_t cellFlags;
    uint8_t cellData[0x86];
    TESWorldSpace* worldSpace;
};

class TESLandTexture : public TESForm {};

class TESObjectLAND : public TESForm {
public:
    void OutputToFile(const char* suffix);

private:
    enum { kBlockCount = 4, kBlockWidth = 17, kVertexCount = kBlockWidth * kBlockWidth, kTextureCount = 12 };

    struct LoadedLandData {
        uint8_t state[0x20];
        float vertexHeights[kBlockCount][kVertexCount];
        uint8_t textureWeights[kBlockCount][kVertexCount][kTextureCount];
        uint8_t geometryData[0x63e0 - 0x4860];
        TESLandTexture* textures[kBlockCount][kTextureCount];
        int gridX;
        int gridY;
        float baseHeight;
    };

    TESLandTexture* GetTexture(uint8_t block, uint16_t layer) const
    {
        if (block >= kBlockCount || layer >= kTextureCount || !loadedData)
            return nullptr;
        return loadedData->textures[block][layer];
    }

    void GetVertex(unsigned int block, int vertex, NiPoint3& point) const
    {
        if (!loadedData) {
            float height = real_c5000000;
            TESWorldSpace* world = parentCell ? parentCell->GetWorldSpace() : nullptr;
            if (world)
                height = world->GetDefaultLandHeight();
            point.x = 0.0f;
            point.y = 0.0f;
            point.z = height;
        } else {
            point.x = static_cast<float>((vertex % kBlockWidth) * 128) + pXOffsetBLOCK[block];
            point.y = static_cast<float>((vertex / kBlockWidth) * 128) + pYOffsetBLOCK[block];
            point.z = loadedData->vertexHeights[block][vertex];
            point.z += loadedData->baseHeight;
        }
    }

    float GetTexturePercent(uint8_t block, uint16_t vertex, uint16_t layer)
    {
        float weight = 0.0f;
        if (block < kBlockCount && vertex < kVertexCount && layer < kTextureCount && loadedData)
            weight = loadedData->textureWeights[block][vertex][layer] * (1.0f / 255.0f);
        return weight;
    }

    uint8_t landState[0x10];
    TESObjectCELL* parentCell;
    uint8_t cellState[8];
    LoadedLandData* loadedData;
};

static_assert(sizeof(BSFile) == 0x1b0, "BSFile layout");
static_assert(sizeof(TESForm) == 0x20, "TESForm layout");

int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);
int FormatBSString(BSString* text, const char* format, ...);

inline int IsEmpty(const char* text)
{
    return !text || !*text;
}

// src: PC_PDB_2019 0x14039ef40
void TESObjectLAND::OutputToFile(const char* apLabel)
{
    char pname[260];
    const int suffixEmpty = IsEmpty(apLabel);
    const int separatorEmpty = IsEmpty(apLabel);
    TESObjectCELL* cell = parentCell;
    const uint32_t landID = formID;
    const uint32_t cellID = cell->formID;
    FormatTextBuffer(pname, sizeof(pname), "Land_%08X_%08X_%d_%d%s%s.txt", cellID, landID,
                     cell->GetDataX(), cell->GetDataY(), (separatorEmpty & 0xff) == 0 ? "_" : "",
                     (suffixEmpty & 0xff) == 0 ? apLabel : "");
    BSFile outFile(pname, NiFile::kWriteOnly, 10240, false);
    BSString outLine;
    // The export owns the string buffer until the file has closed.
    char* buffer;

    for (uint8_t block = 0; block < kBlockCount; ++block) {
        outLine.Set("----------------------------------------\n", 0);
        outFile.Write(outLine.c_str(), outLine.length());
        const unsigned int blockNumber = block;
        FormatBSString(&outLine, "----------------Block %u----------------\n", blockNumber);
        outFile.Write(outLine.c_str(), outLine.length());
        outLine.Set("----------------------------------------\n", 0);
        outFile.Write(outLine.c_str(), outLine.length());
        outLine.Set("-----Textures-----\n", 0);
        outFile.Write(outLine.c_str(), outLine.length());

        for (uint16_t layer = 0; layer < kTextureCount; ++layer) {
            TESLandTexture* texture = GetTexture(block, layer);
            if (texture) {
                const uint32_t textureID = texture->formID;
                FormatBSString(&outLine, "%u: %08x '%s'\n", layer, textureID, texture->GetFormEditorID());
                outFile.Write(outLine.c_str(), outLine.length());
            } else {
                FormatBSString(&outLine, "%u:\n", layer);
                outFile.Write(outLine.c_str(), outLine.length());
            }
        }

        outLine.Set("-----Vertices-----\n", 0);
        outFile.Write(outLine.c_str(), outLine.length());
        for (uint16_t row = 0; row < kBlockWidth; ++row) {
            FormatBSString(&outLine, "%02u:", row);
            outFile.Write(outLine.c_str(), outLine.length());
            const int rowBase = row * kBlockWidth;
            for (uint16_t column = 0; column < kBlockWidth; ++column) {
                NiPoint3 point;
                GetVertex(blockNumber, rowBase + column, point);
                FormatBSString(&outLine, " %04.02f", point.z);
                outFile.Write(outLine.c_str(), outLine.length());
            }
            FormatBSString(&outLine, "\n");
            outFile.Write(outLine.c_str(), outLine.length());
        }

        outLine.Set("-----Texture percents-----\n", 0);
        outFile.Write(outLine.c_str(), outLine.length());
        for (uint16_t row = 0; row < kBlockWidth; ++row) {
            for (uint16_t column = 0; column < kBlockWidth; ++column) {
                FormatBSString(&outLine, "%02u, %02u:", row, column);
                outFile.Write(outLine.c_str(), outLine.length());
                for (uint16_t layer = 0; layer < kTextureCount; ++layer) {
                    FormatBSString(&outLine, " %04.02f", GetTexturePercent(block, column + row * kBlockWidth, layer));
                    outFile.Write(outLine.c_str(), outLine.length());
                }
                FormatBSString(&outLine, "\n");
                outFile.Write(outLine.c_str(), outLine.length());
            }
        }
        FormatBSString(&outLine, "\n");
        buffer = outLine.data();
        outFile.Write(buffer ? buffer : "", outLine.length());
    }
    outFile.Close();
    if (buffer)
        MemoryManager::GetSingleton()->Deallocate(buffer, false);
}
}   // namespace ns_TESObjectLAND_OutputToFile

// @f4 0x14039f810  shared/tesforms/world/TESLand.cpp:5365
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_TESObjectLAND_DrawLandBorder {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// Restore the active memory context on every return.
struct AutoMemContext {
  unsigned int previous;
  AutoMemContext(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
  ~AutoMemContext() { etMemContextS = previous; }
};

// The vector operands use aligned loads.
class __declspec(align(16)) NiPoint3A16 : public NiPoint3A {
public:
  NiPoint3A16() {}
  NiPoint3A16(float fx, float fy, float fz) { x = fx; y = fy; z = fz; }
  NiPoint3A16 operator+(const NiPoint3A16 &pt) const {
    NiPoint3A16 r;
    _mm_store_ps(&r.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x)));
    return r;
  }
  NiPoint3A16 operator-(const NiPoint3A16 &pt) const {
    NiPoint3A16 r;
    _mm_store_ps(&r.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x)));
    return r;
  }
};

class NiColorA {
public:
  float r, g, b, a;
  NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(1.0f) {}
  NiColorA(float fr, float fg, float fb, float fa) : r(fr), g(fg), b(fb), a(fa) {}
};

extern SettingT<GameSettingCollection> fBSUnitsPerFoot;
extern SettingT<INISettingCollection> fLandBorderHeightFt;
extern SettingT<INISettingCollection> fQuadBorderHeightFt;
extern SettingT<INISettingCollection> iLandBorder1R;
extern SettingT<INISettingCollection> iLandBorder1G;
extern SettingT<INISettingCollection> iLandBorder1B;
extern SettingT<INISettingCollection> iLandBorder2R;
extern SettingT<INISettingCollection> iLandBorder2G;
extern SettingT<INISettingCollection> iLandBorder2B;
extern SettingT<INISettingCollection> iQuadBorderR;
extern SettingT<INISettingCollection> iQuadBorderG;
extern SettingT<INISettingCollection> iQuadBorderB;

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *p) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
  ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  NiPointer &operator=(T *p) {
    T *old = m_pObject;
    if (old != p) {
      if (p) p->IncRefCount();
      m_pObject = p;
      if (old) old->DecRefCount();
    }
    return *this;
  }
};

// Stand-in hierarchy: only the virtual slots and fields this function touches are named.
class NiObject : public NiRefObject {
public:
  virtual void unresolved_vfunc_02(); virtual void unresolved_vfunc_03(); virtual void unresolved_vfunc_04();
  virtual void unresolved_vfunc_05(); virtual void unresolved_vfunc_06(); virtual void unresolved_vfunc_07();
  virtual void unresolved_vfunc_08(); virtual void unresolved_vfunc_09(); virtual void unresolved_vfunc_10();
  virtual void unresolved_vfunc_11(); virtual void unresolved_vfunc_12(); virtual void unresolved_vfunc_13();
  virtual void unresolved_vfunc_14(); virtual void unresolved_vfunc_15(); virtual void unresolved_vfunc_16();
  virtual void unresolved_vfunc_17(); virtual void unresolved_vfunc_18(); virtual void unresolved_vfunc_19();
  virtual void unresolved_vfunc_20(); virtual void unresolved_vfunc_21(); virtual void unresolved_vfunc_22();
  virtual void unresolved_vfunc_23(); virtual void unresolved_vfunc_24(); virtual void unresolved_vfunc_25();
  virtual void unresolved_vfunc_26(); virtual void unresolved_vfunc_27(); virtual void unresolved_vfunc_28();
  virtual void unresolved_vfunc_29(); virtual void unresolved_vfunc_30(); virtual void unresolved_vfunc_31();
  virtual void unresolved_vfunc_32(); virtual void unresolved_vfunc_33(); virtual void unresolved_vfunc_34();
  virtual void unresolved_vfunc_35(); virtual void unresolved_vfunc_36(); virtual void unresolved_vfunc_37();
  virtual void unresolved_vfunc_38(); virtual void unresolved_vfunc_39();
  // NiMemObject's allocation through the engine heap
  static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};

class NiTimeController;
class NiObjectNET : public NiObject {
protected:
  NiObjectNET();   // 0x141b97f10
public:
  void *m_kName;
  NiTimeController* m_spControllers;
  NiExtraDataContainer* m_pExtra;
};

class NiProperty : public NiObjectNET {
public:
  virtual int Type() const;
};

template<class T, class Owner> class NiTFlags {
public:
  T Flags;
  NiTFlags(T flags) : Flags(flags) {}
  void SetBit(bool enable, T mask) {
    if (enable) Flags |= mask;
    else Flags &= ~mask;
  }
};

class NiAlphaProperty : public NiProperty {
public:
  NiAlphaProperty() : m_uFlags(0xec), m_ucAlphaTestRef(0) {}
  virtual int Type() const;
  void SetAlphaBlending(bool b) { m_uFlags.SetBit(b, 1); }
  NiTFlags<unsigned short, NiProperty> m_uFlags;
  unsigned char m_ucAlphaTestRef;  // 0x2a
};

class NiUpdateData {
public:
  float fTime;
  NiCamera* pCamera;
  unsigned int uiFlags, uiRenderObjects, uiFadeNodeDepth;
  NiUpdateData() : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};

class BSGeometry;
class NiAVObject : public NiObject {
public:
  virtual void UpdateControllers(NiUpdateData &arData);   // slot 40
  virtual void PerformOp(void *arOperation);             // slot 41
  virtual void AttachProperty(NiAlphaProperty *apProp);   // slot 42 (+0x150)
  void Update(NiUpdateData &arData);   // 0x141ba3be0
  char pad10[0x60 - 0x10];
  NiPoint3 m_kLocalTranslate;   // m_kLocal.m_Translate, 0x60
  char pad6c[0x120 - 0x6c];
};

class BSShaderProperty : public NiObjectNET {
public:
  virtual void unresolved_vfunc_40();
  virtual void unresolved_vfunc_41();
  virtual bool SetupGeometry(BSGeometry *apGeometry);   // slot 42 (+0x150)
  void SetFlag(unsigned int aiFlag, bool abSetFlag);    // 0x1427bc3e0
};
class BSEffectShaderProperty : public BSShaderProperty {
public:
  BSEffectShaderProperty();   // 0x1427caac0
  char pad[0x88 - 0x28];
};

class BSGeometry : public NiAVObject {
public:
  char pad120[0x10];
  NiPointer<NiAlphaProperty> spAlphaProperty;    // 0x130
  NiPointer<BSShaderProperty> spShaderProperty;  // 0x138
};
class BSTriShape : public BSGeometry {};

class NiNode : public NiAVObject {
public:
  virtual void unresolved_vfunc_43(); virtual void unresolved_vfunc_44(); virtual void unresolved_vfunc_45();
  virtual void unresolved_vfunc_46(); virtual void unresolved_vfunc_47(); virtual void unresolved_vfunc_48();
  virtual void unresolved_vfunc_49(); virtual void unresolved_vfunc_50(); virtual void unresolved_vfunc_51();
  virtual void unresolved_vfunc_52(); virtual void unresolved_vfunc_53(); virtual void unresolved_vfunc_54();
  virtual void unresolved_vfunc_55(); virtual void unresolved_vfunc_56(); virtual void unresolved_vfunc_57();
  virtual void AttachChild(NiAVObject *apChild, bool abFirstAvail);   // slot 58 (+0x1d0)
  virtual void unresolved_vfunc_59();
  virtual void unresolved_vfunc_60();
  virtual void DetachChild(NiAVObject *apChild);   // slot 61 (+0x1e8)
};

namespace BSGraphics {
namespace Utility {
BSTriShape *CreateTriShape(unsigned int auiNumTriangles, unsigned short *apIndices, unsigned int auiNumVertices,
                           NiPoint3 *apPositions, NiPoint2 *apTexCoords0, NiColorA *apTexCoords1, NiPoint3 *apNormals,
                           NiPoint3 *apBinormals, NiPoint3 *apTangents, NiColorA *apColors,
                           NiColorA *apSkinBoneWeights, unsigned char *apSkinBoneIndices, NiColorA *apLandscapeData1,
                           NiColorA *apLandscapeData2, float *apEyeData, bool aGeneratePositionData);
}
}

// Default height for an unloaded world cell.
extern const float real_c5000000;
class TESWorldSpace {
public:
  float GetDefaultLandHeight();
};
class TESObjectCELL {
public:
  NiNode *Get3D() const;
  bool IsInterior() const { return (cCellFlags & 1) != 0; }
  char pad00[0x40];
  unsigned char cCellFlags;   // 0x40
  char pad41[0xc8 - 0x41];
  TESWorldSpace *pWorldSpace;   // 0xc8
};


class QueuedFile;
class TESObjectLAND {
public:
  struct LoadedLandData {
    char pad[0x63b0];
    NiPointer<BSTriShape> spBorder;   // 0x63b0
  };
  float GetWorldCellX() const;
  float GetWorldCellY() const;
  bool GetCoordData(COORD_DATA *cdata, const NiPoint3 &coord, unsigned int auiFlags) const;
  bool GetLandHeight(const COORD_DATA &cdata, float &height);
  void DrawLandBorder(bool abShow, unsigned int auiColor1);

  char pad00[0x30];
  TESObjectCELL *pParentCell;      // 0x30
  QueuedFile* spQueuedTextures;          // 0x38
  LoadedLandData *pLoadedData;     // 0x40
};

struct SetVertFunc {
  NiPoint3 *&pvertices;
  NiPoint3A16 &tmppt;
  NiPoint3A16 &worldshift;
  unsigned int &uibottomCount;
  bool &bedge;
  float &fLandBorderHeight;
  float &fQuadBorderHeight;
  NiColorA *&pcolors;
  NiColorA &color1;
  NiColorA &color2;
  NiColorA &quadcolor;
};

// The closure is the first parameter at each out-of-line call.
// @f4-second-body 0x1403a93a0
void TESLand_lambda_b263f41a_operator_call(const SetVertFunc *self, unsigned int auiLineIdx) {
  self->pvertices[auiLineIdx] = self->tmppt - self->worldshift;
  if (auiLineIdx >= self->uibottomCount) {
    if (self->bedge)
      self->pvertices[auiLineIdx].z += self->fLandBorderHeight;
    else
      self->pvertices[auiLineIdx].z += self->fQuadBorderHeight;
  }
  if (self->bedge) {
    if (auiLineIdx & 1)
      self->pcolors[auiLineIdx] = self->color1;
    else
      self->pcolors[auiLineIdx] = self->color2;
  } else
    self->pcolors[auiLineIdx] = self->quadcolor;
}

// src: PC_PDB_2019 0x14039f810
void TESObjectLAND::DrawLandBorder(bool abShow, unsigned int auiColor1) {
  AutoMemContext context(0x69);
  unsigned int uibottomCount = 194;
  if (!pLoadedData)
    return;
  NiNode *root = pParentCell->Get3D();
  if (!root)
    return;
  if (pLoadedData->spBorder) {
    root->DetachChild(pLoadedData->spBorder);
    pLoadedData->spBorder = 0;
  }
  if (!abShow)
    return;

  NiPoint3A16 worldshift(GetWorldCellX(), GetWorldCellY(), 0.0f);
  MemoryManager::AutoScrapBuffer pvertexBuffer(0x1230, 8);
  MemoryManager::AutoScrapBuffer pcolorBuffer(0x1840, 8);
  MemoryManager::AutoScrapBuffer ptriangleBuffer(0x918, 8);
  NiPoint3 *pvertices = (NiPoint3 *)pvertexBuffer.pPtr;
  NiColorA *pcolors = (NiColorA *)pcolorBuffer.pPtr;
  unsigned short *ptriangles = (unsigned short *)ptriangleBuffer.pPtr;
  float fLandBorderHeight = fLandBorderHeightFt.uValue.f * fBSUnitsPerFoot.uValue.f;
  float fQuadBorderHeight = fQuadBorderHeightFt.uValue.f * fBSUnitsPerFoot.uValue.f;
  const float fcolorScale = 1.0f / 255.0f;
  NiColorA color1;
  if (auiColor1) {
    color1.r = (auiColor1 & 0xff) * fcolorScale;
    color1.g = ((auiColor1 >> 8) & 0xff) * fcolorScale;
    color1.b = ((auiColor1 >> 16) & 0xff) * fcolorScale;
    color1.a = (auiColor1 >> 24) * fcolorScale;
  } else {
    color1 = NiColorA(iLandBorder1R.uValue.i * fcolorScale, iLandBorder1G.uValue.i * fcolorScale,
                      iLandBorder1B.uValue.i * fcolorScale, 1.0f);
  }
  NiColorA color2;
  color2 = NiColorA(iLandBorder2R.uValue.i * fcolorScale, iLandBorder2G.uValue.i * fcolorScale,
                    iLandBorder2B.uValue.i * fcolorScale, 1.0f);
  NiColorA quadcolor;
  quadcolor = NiColorA(iQuadBorderR.uValue.i * fcolorScale, iQuadBorderG.uValue.i * fcolorScale,
                       iQuadBorderB.uValue.i * fcolorScale, 1.0f);

  for (unsigned short x = 0; x < 33; ++x) {
    for (unsigned short y = 0; y < 33; ++y) {
      bool bedge = x == 0 || y == 0 || x == 32 || y == 32;
      bool bquad = x == 16 || y == 16;
      if (!bedge && !bquad)
        continue;
      NiPoint3A16 tmppt = NiPoint3A16(x * 128.0f, y * 128.0f, 0.0f) + worldshift;
      COORD_DATA cdata;
      float ftmphgt;
      if (!GetCoordData(&cdata, tmppt, 0)) {
        float fHeight = real_c5000000;
        if (pParentCell && !pParentCell->IsInterior() && pParentCell->pWorldSpace)
          fHeight = pParentCell->pWorldSpace->GetDefaultLandHeight();
        ftmphgt = fHeight;
      } else {
        GetLandHeight(cdata, ftmphgt);
      }
      tmppt.z = ftmphgt + 5.0f;
      SetVertFunc setvertfunc = {pvertices, tmppt, worldshift, uibottomCount, bedge,
                                                             fLandBorderHeight, fQuadBorderHeight, pcolors,
                                                             color1, color2, quadcolor};
      if (y == 0) {
        TESLand_lambda_b263f41a_operator_call(&setvertfunc, x);
        TESLand_lambda_b263f41a_operator_call(&setvertfunc, x + 194);
      } else if (x == 32) {
        TESLand_lambda_b263f41a_operator_call(&setvertfunc, y + 32);
        TESLand_lambda_b263f41a_operator_call(&setvertfunc, y + 32 + 194);
      } else if (y == 32) {
        TESLand_lambda_b263f41a_operator_call(&setvertfunc, 96 - x);
        TESLand_lambda_b263f41a_operator_call(&setvertfunc, 96 - x + 194);
      } else if (x == 0) {
        TESLand_lambda_b263f41a_operator_call(&setvertfunc, 128 - y);
        TESLand_lambda_b263f41a_operator_call(&setvertfunc, 128 - y + 194);
      }
      bedge = false;
      if (x == 16) {
        TESLand_lambda_b263f41a_operator_call(&setvertfunc, y + 128);
        TESLand_lambda_b263f41a_operator_call(&setvertfunc, y + 128 + 194);
      }
      if (y == 16) {
        TESLand_lambda_b263f41a_operator_call(&setvertfunc, x + 161);
        TESLand_lambda_b263f41a_operator_call(&setvertfunc, x + 161 + 194);
      }
    }
  }

  unsigned short uitri = 0;
  for (unsigned short i = 0; i < 194; ++i) {
    if (i == 160)
      continue;
    ptriangles[uitri] = i;
    ptriangles[uitri + 1] = i + 195;
    ptriangles[uitri + 2] = i + 1;
    ptriangles[uitri + 3] = i;
    ptriangles[uitri + 4] = i + 194;
    ptriangles[uitri + 5] = i + 195;
    if (i == 127) {
      ptriangles[uitri + 1] = 194;
      ptriangles[uitri + 2] = 0;
      ptriangles[uitri + 5] = 194;
    }
    uitri += 6;
  }

  pLoadedData->spBorder = BSGraphics::Utility::CreateTriShape(384, ptriangles, 388, pvertices, 0, 0, 0, 0, 0, pcolors,
                                                              0, 0, 0, 0, 0, false);
  NiPointer<NiAlphaProperty> spalpha = new NiAlphaProperty;
  spalpha->SetAlphaBlending(true);
  pLoadedData->spBorder->AttachProperty(spalpha);
  BSShaderProperty *pshader = new BSEffectShaderProperty;
  pshader->SetFlag(31, true);
  pshader->SetFlag(32, false);
  pshader->SetFlag(36, true);
  BSTriShape *pborder = pLoadedData->spBorder;
  if (pshader)
    pshader->SetupGeometry(pborder);
  pborder->spShaderProperty = pshader;
  pLoadedData->spBorder->m_kLocalTranslate = worldshift;
  root->AttachChild(pLoadedData->spBorder, true);
  NiUpdateData UpdateData;
  pLoadedData->spBorder->Update(UpdateData);
}
}   // namespace ns_TESObjectLAND_DrawLandBorder
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1403a08f0  shared/tesforms/world/TESLand.cpp:1339
namespace ns_TESObjectLAND_LoadVertices {
extern __declspec(thread) int etMemContextS;
extern uint8_t TES_bLoadingMenuOpen;

class TESObjectLAND;

extern "C" TESFile* TESForm_GetFile(void*, int);
bool TESObjectLAND_CreateLandscape(TESObjectLAND*);
bool TESObjectLAND_LoadVerticesIntoArrays(TESObjectLAND*);
void TESObjectLAND_Attach3D(TESObjectLAND*, bool);


struct LoadedLandData
{
    void* ppMesh[4];
};

class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    OBJ_LAND Data;
    TESObjectCELL* pParentCell;
    QueuedFile* spQueuedTextures;
    LoadedLandData* pLoadedData;

    bool LoadVertices(bool abLoad3D, bool abCreateHavokData);
};

struct TlsGuard
{
    int saved;
    TlsGuard() : saved(etMemContextS) { etMemContextS = 0x69; }
    ~TlsGuard() { etMemContextS = saved; }
};

bool TESObjectLAND::LoadVertices(bool abLoad3D, bool abCreateHavokData)
{
    TlsGuard guard;
    if (TES_bLoadingMenuOpen != 0)
    {
        abLoad3D = false;
    }

    if ((Data.iFlags & 8) != 0)
    {
        if (pLoadedData->ppMesh[0] == 0)
        {
            if (abLoad3D)
            {
                TESObjectLAND_Attach3D(this, abCreateHavokData);
            }
        }
    }
    else if (((uint8_t)(Data.iFlags >> 10) & 1) != 0 || ((Data.iFlags & 0x27) != 0 && TESForm_GetFile(this, -1) != 0))
    {
        TESObjectLAND_CreateLandscape(this);
        bool result = TESObjectLAND_LoadVerticesIntoArrays(this);
        Data.iFlags |= 8;
        if (abLoad3D)
        {
            TESObjectLAND_Attach3D(this, abCreateHavokData);
        }
        return result;
    }
    else
    {
        TESObjectLAND_CreateLandscape(this);
        if (abLoad3D)
        {
            TESObjectLAND_Attach3D(this, abCreateHavokData);
        }
    }

    return true;
}
}   // namespace ns_TESObjectLAND_LoadVertices

// @f4 0x1403a1fe0  shared/tesforms/world/TESLand.cpp:3142
namespace ns_TESObjectLAND_Detach3D {
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};


class QueuedFile : public IOTask {
public:
    void DecRefCount() {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis();
    }
    void DeleteThis() { delete this; }
};



class NiAVObject : public NiRefObject {
public:
    virtual void GetRTTI();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void Unknown43();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void SetAppCulled(bool abCulled);
};

class NiNode : public NiAVObject {
public:
    NiAVObject* GetAt(uint16_t ausIndex) const { return ausIndex < usSize ? ppChildren[ausIndex] : 0; }

    uint8_t pad10[0x118];
    NiAVObject** ppChildren;
    uint16_t usCapacity;
    uint16_t usSize;
};

class BSGeometry;

class BSShaderProperty : public NiRefObject {
public:
    virtual void GetRTTI();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetupGeometry(BSGeometry* apGeometry);

    BSGeometry* pOwner;
};


namespace BSGraphics {
    class TriShape;

    class Renderer {
    public:
        void DecRef(TriShape* apShape);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

class BSGeometry {
public:
    void SetRendererData(BSGraphics::TriShape* apShape);

    void SetShaderProperty(BSShaderProperty* apProperty) {
        spShaderProperty = apProperty;
        if (spShaderProperty && spShaderProperty->pOwner != this)
            spShaderProperty->SetupGeometry(this);
    }

    uint8_t pad00[0x100];
    NiPointer<BSShaderProperty> spShaderProperty;
    uint8_t pad108[0x30];
    NiPointer<NiProperty> spAlphaProperty;
    uint8_t pad140[0x8];
    BSGraphics::TriShape* pRendererData;
};

class BSMultiBoundNode;

class BGSTerrainBlock {
public:
    virtual void Unknown00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void Unknown60();
    virtual void Detach(BSMultiBoundNode* apNode);
};

class BSMultiBoundNode : public NiRefObject {
public:
    uint8_t pad10[0x18];
    BGSTerrainBlock* pBlock;
};


class TESForm {
public:
    virtual ~TESForm();

    uint8_t pad08[0xc];
    uint32_t formID;
    uint32_t unk18;
    uint32_t unk1c;
};

class TESObjectCELL : public TESForm {
public:
    NiNode* Get3D() const;
};

struct OBJ_LAND {
    uint32_t uiFlags;
};

namespace BSPreCulledObjects {
    void UpdateIDto3DMap(uint32_t auiID, NiAVObject* apObject);
    void RemoveVisibilityCallBackForID(uint32_t auiID);
    void RemoveVisibilityCallBackForObj(NiAVObject* apObject);
}

namespace BSPrecomputedVisibility {
    class MultiCellVisibilityData {
    public:
        void UnregisterDynamicObject(NiAVObject* apObject);
    };
}

extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

class TESObjectLAND : public TESForm, public TESChildCell {
public:
    struct LoadedLandData {
        NiAVObject* pMesh[4];
        uint8_t pad20[0x6370];
        BSGeometry* pGeometry[4];
        NiPointer<BSMultiBoundNode> spMultiBound;
    };

    void Detach3D();
    bool GetParentCellFlag() const { return (Data.uiFlags >> 10) & 1; }

    OBJ_LAND Data;
    uint32_t pad2c;
    TESObjectCELL* pParentCell;
    NiPointer<QueuedFile> spQueuedTextures;
    LoadedLandData* pLoadedData;
};

// src: PC_PDB_2019 0x1403a1fe0
void TESObjectLAND::Detach3D()
{
    MemoryContextScope context(0x69);
    spQueuedTextures = 0;
    if (pLoadedData) {
        uint32_t uiID = GetParentCellFlag() ? pParentCell->formID : formID;
        BSPreCulledObjects::UpdateIDto3DMap(uiID, 0);
        BSPreCulledObjects::RemoveVisibilityCallBackForID(uiID);
        if (pLoadedData->pMesh[0]) {
            NiNode* p3D = pParentCell->Get3D();
            NiAVObject* pObject = p3D ? p3D->GetAt(2) : 0;
            BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->UnregisterDynamicObject(pObject);
            BSPreCulledObjects::RemoveVisibilityCallBackForObj(pObject);
        }
        for (int i = 0; i < 4; ++i) {
            if (pLoadedData->pMesh[i])
                pLoadedData->pMesh[i]->SetAppCulled(false);
            pLoadedData->pMesh[i] = 0;
            if (pLoadedData->pGeometry[i] && pLoadedData->pGeometry[i]->pRendererData) {
                pLoadedData->pGeometry[i]->spAlphaProperty = 0;
                BSGraphics_gRenderer.DecRef(pLoadedData->pGeometry[i]->pRendererData);
                pLoadedData->pGeometry[i]->SetRendererData(0);
                if (pLoadedData->pGeometry[i]->spShaderProperty) {
                    pLoadedData->pGeometry[i]->spShaderProperty->SetupGeometry(0);
                    pLoadedData->pGeometry[i]->SetShaderProperty(0);
                }
            }
        }
        if (pLoadedData->spMultiBound) {
            if (pLoadedData->spMultiBound->pBlock)
                pLoadedData->spMultiBound->pBlock->Detach(pLoadedData->spMultiBound);
            pLoadedData->spMultiBound = 0;
        }
    }
}
}   // namespace ns_TESObjectLAND_Detach3D

// @f4 0x1403a61f0  shared/tesforms/world/TESLand.cpp:3386
namespace ns_TESObjectLAND_CreateLandscape {
// Creates the land's loaded data at the default height when it has none yet, filling the height, colour and
// normal arrays and clearing the texture arrays, in the terrain memory context.
// src: PC_PDB_2019 0x1403a61f0 (function name)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, bases, layouts and the enumeration
// of the stand-in types; untouched ranges are gaps named by their offset)


// Private stand-ins until include/ has the types.
class TESObjectCELL;
class TESWorldSpace;

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_TERRAIN = 0x69
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};






// src: PDB 1.10.155 (method with its parameter; a private stand-in until include/ has the type)
class TESWorldSpace
{
public:
    float GetDefaultLandHeight();
};

// src: PDB 1.10.155 (bases, the constructor, method GetDataXandY with its parameters, the members used at
// their offsets, the size, 0xf0, gaps named by their offset)
class TESObjectCELL : public TESForm
{
public:
    TESObjectCELL();

    void GetDataXandY(int& arX, int& arY) const;

    unsigned char unknown020[0x20];
    unsigned short sCellFlags;    // 40
    unsigned char unknown042[0x86];
    TESWorldSpace* pWorldSpace;    // c8
    unsigned char unknown0d0[0x20];
};

// src: PDB 1.10.155 (bases, the constructor, the overrides declared, members at their offsets, static members,
// the nested struct, the size, 0x48)
class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    struct LoadedLandData;

    TESObjectLAND();

    virtual ~TESObjectLAND();
    virtual TESObjectCELL* GetSaveParentCell() const;

    bool CreateLandscape();

    static bool bStaticsDefined;
    static int iLANDsinuse;
    static int iGrassEvalSize;
    static SettingT<INISettingCollection> sDefaultLandDiffuseTexture;
    static SettingT<INISettingCollection> sDefaultLandNormalTexture;
    static SettingT<INISettingCollection> sDefaultLandSpecularTexture;

    OBJ_LAND Data;                                  // 28
    TESObjectCELL* pParentCell;                     // 30
    NiPointer<QueuedFile> spQueuedTextures;         // 38
    TESObjectLAND::LoadedLandData* pLoadedData;     // 40
};

// src: PDB 1.10.155 (method, members at their offsets, the size, 0x6578)
struct TESObjectLAND::LoadedLandData
{
    static LoadedLandData* Request();

    NiNode* ppMesh[4];                                       // 0000
    float pfHeights[1156];                                   // 0020
    unsigned char pPercentArrays[4][289][12];                // 1230
    unsigned char pColors[4][289][3];                        // 4860
    CHAR_NORM pNormals[4][289];                              // 55ec
    unsigned char unknown6378[0x18];
    NiPointer<BSTriShape> spGeom[4];                         // 6390
    NiPointer<BSTriShape> spBorder;                          // 63b0
    NiPoint2 HeightExtents;                                  // 63b8
    TESLandTexture* pDefQuadTexture[4];                      // 63c0
    TESLandTexture* pQuadTextureArray[4][12];                // 63e0
    int iCellX;                                              // 6560
    int iCellY;                                              // 6564
    float fBaseHeight;                                       // 6568
    TESObjectLAND::LoadedLandData* pNext;                    // 6570
};

bool TESObjectLAND::CreateLandscape()
{
    AutoMemContext memContext(MC_GAME_TERRAIN, false, __FILE__, __LINE__);
    if (pLoadedData)
        return false;

    pLoadedData = LoadedLandData::Request();
    pParentCell->GetDataXandY(pLoadedData->iCellX, pLoadedData->iCellY);

    float fDefaultHeight = -2048.0f;
    if (pParentCell && (pParentCell->sCellFlags & 1) == 0 && pParentCell->pWorldSpace)
        fDefaultHeight = pParentCell->pWorldSpace->GetDefaultLandHeight();

    for (unsigned int uiQuad = 0; uiQuad < 4; ++uiQuad)
    {
        for (unsigned int uiVertex = 0; uiVertex < 289; ++uiVertex)
        {
            pLoadedData->pfHeights[uiQuad * 289 + uiVertex] = fDefaultHeight;
            pLoadedData->pNormals[uiQuad][uiVertex].cX = 0;
            pLoadedData->pNormals[uiQuad][uiVertex].cY = 0;
            pLoadedData->pNormals[uiQuad][uiVertex].cZ = 0x7f;
            pLoadedData->pColors[uiQuad][uiVertex][0] = 0xff;
            pLoadedData->pColors[uiQuad][uiVertex][1] = 0xff;
            pLoadedData->pColors[uiQuad][uiVertex][2] = 0xff;
            memset(pLoadedData->pPercentArrays, 0, sizeof(pLoadedData->pPercentArrays));
        }
        memset(pLoadedData->pQuadTextureArray[uiQuad], 0, sizeof(pLoadedData->pQuadTextureArray[uiQuad]));
    }

    return true;
}
}   // namespace ns_TESObjectLAND_CreateLandscape

// @f4 0x1403a6d40  shared/tesforms/world/TESLand.cpp:2676
namespace ns_TESObjectLAND_MakeLandTriStrips {
extern __declspec(thread) int etMemContextS;

void TESObjectLAND_CreateGeometry(void* pLoadedData, unsigned int block);
__declspec(noalias) void TESObjectLAND_GetWorldOffsetForBlock(void* self, NiPoint3* out, int block);

class BSGeometry
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual void v04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(int arg);
};

class LandMesh : public BSGeometry
{
public:
    char pad_0008[0x58];
    float x;
    float y;
    float z;
};

class LoadedLandData
{
public:
    uint8_t pad0[0x6390];
    LandMesh* pMeshes[4];
};

class TESObjectLAND
{
public:
    uint8_t pad0[0x40];
    LoadedLandData* pLoadedData;

    void MakeLandTriStrips(unsigned char aiBlock);
};

struct TlsGuard
{
    unsigned int saved;
    TlsGuard() : saved(etMemContextS) { etMemContextS = 0x69; }
    ~TlsGuard() { etMemContextS = saved; }
};

void TESObjectLAND::MakeLandTriStrips(unsigned char aiBlock)
{
    TlsGuard guard;
    TESObjectLAND_CreateGeometry(pLoadedData, aiBlock);
    if (aiBlock < 4 && pLoadedData != 0)
    {
        NiPoint3 blockcenter;
        TESObjectLAND_GetWorldOffsetForBlock(this, &blockcenter, aiBlock);
        float x = blockcenter.x;
        float y = blockcenter.y;
        LandMesh* pMesh = pLoadedData->pMeshes[aiBlock];
        pMesh->x = x;
        float z = blockcenter.z;
        pMesh->y = y;
        pMesh->z = z;
        pLoadedData->pMeshes[aiBlock]->UpdateWorldData(0);
        pLoadedData->pMeshes[aiBlock]->UpdateWorldData(0);
    }
}
}   // namespace ns_TESObjectLAND_MakeLandTriStrips

// @f4 0x1403a7ad0  shared/tesforms/world/TESLand.cpp:6005
namespace ns_TESObjectLAND_LoadedLandData_Request {
extern "C" __declspec(thread) uint32_t etMemContextS;

struct TLSAutoTag {
    uint32_t prev;
    inline TLSAutoTag(uint32_t tag) {
        prev = etMemContextS;
        etMemContextS = tag;
    }
    inline ~TLSAutoTag() {
        etMemContextS = prev;
    }
};

struct LoadedLandData {
    uint8_t unk0[0x6570];
    LoadedLandData* next;
};

extern "C" {
    void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* tlsIdx);
    LoadedLandData* __fastcall TESObjectLAND_LoadedLandData_ctor(void* mem);

    extern BSSpinLock LoadedLandDataCacheLock;
    extern LoadedLandData* pLoadedLandDataFreeHead;
    extern uint32_t uiCurrentOutstanding;
    extern uint32_t uiCurrentCacheSize;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern MemoryManager MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 0x1403a7ad0
LoadedLandData* __fastcall LoadedLandData_Request() {
    LoadedLandData* res = nullptr;
    {
        BSAutoLock<BSSpinLock> guard(LoadedLandDataCacheLock);
        LoadedLandData* head = pLoadedLandDataFreeHead;
        ++uiCurrentOutstanding;
        if (head) {
            res = head;
            LoadedLandData* next = head->next;
            --uiCurrentCacheSize;
            pLoadedLandDataFreeHead = next;
        }
    }
    if (!res) {
        TLSAutoTag tag(0x69);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* mem = MemoryManager_Instance_cbuffer.Allocate(0x6578, 0, false);
        LoadedLandData* created = nullptr;
        if (mem) {
            created = TESObjectLAND_LoadedLandData_ctor(mem);
        }
        return created;
    }
    return res;
}
}   // namespace ns_TESObjectLAND_LoadedLandData_Request

// @f4 0x1403a7e40  shared/tesforms/world/TESLand.cpp:6075
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectLAND_LoadedLandData_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};




// src: PC_PDB_2019 (NiObjectGarbage: objects released later instead of at once)
class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& arspObject);   // 0x141ba5830
};


extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // the TESDataHandler singleton

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pItems = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }
};


class TESObjectLAND
{
public:
    // src: PC_PDB_2019 (TESObjectLAND::LoadedLandData, 25976 bytes; the members before 0x6378 are plain data)
    class LoadedLandData
    {
    private:
        ~LoadedLandData();

        char pad0000[0x6378];
        BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> SaveLoadHfDataA;   // 0x6378
        NiPointer<BSTriShape> spGeom[4];                                           // 0x6390
        NiPointer<BSTriShape> spBorder;                                            // 0x63b0
        NiPoint2 HeightExtents;                                                    // 0x63b8
        TESLandTexture* pDefQuadTexture[4];                                        // 0x63c0
        TESLandTexture* pQuadTextureArray[4][12];                                  // 0x63e0
        int iCellX;                                                                // 0x6560
        int iCellY;                                                                // 0x6564
        float fBaseHeight;                                                         // 0x6568
        LoadedLandData* pNext;                                                     // 0x6570
    };
};


// src: PC_PDB_2019 0x1403a7e40
TESObjectLAND::LoadedLandData::~LoadedLandData()
{
    MemoryContextScope kContext(0x69);
    for (uint32_t i = 0; i < 4; ++i)
    {
        if (spGeom[i] && BSTSingletonSDMBase_pinstanceS_TESDataHandler && !BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData)
            NiObjectGarbage::Add(NiPointer<NiRefObject>(spGeom[i]));
        spGeom[i] = 0;
    }
}
}   // namespace ns_TESObjectLAND_LoadedLandData_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403a9ee0  Havok/physics/custom/collide/shape/material/hknpBSMaterial.h:58
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpBSMaterialProperties_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;






// Bethesda's table of physics materials.  src: PC_PDB_2019 0x1403a9ee0 (type, field name and type)
struct hknpBSMaterialProperties : public hkReferencedObject {
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpBSMaterialProperties();

    hkArray<hknpBSMaterial> m_MaterialA;    // +10
};

// The array destroys the materials.  src: PC_PDB_2019 0x1403a9ee0
hknpBSMaterialProperties::~hknpBSMaterialProperties()
{
}
}   // namespace ns_hknpBSMaterialProperties_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1429cb6f0  shared/tesforms/world/TESLand.cpp:529
namespace ns_init_bCurrentCellOnly {
// src: PC_PDB_2019 0x1429cb6f0: bCurrentCellOnly. One definition, two functions: its dynamic initializer 0x1429cb6f0 and its atexit
// destructor 0x142b68aa0.
SettingT<INISettingCollection> bCurrentCellOnly("bCurrentCellOnly:Landscape", false);
}   // namespace ns_init_bCurrentCellOnly

// @f4 0x1429cb750  shared/tesforms/world/TESLand.cpp:98
namespace ns_init_bDisableLandTextureLoad {
// src: PC_PDB_2019 0x1429cb750: bDisableLandTextureLoad. One definition, two functions: its dynamic initializer 0x1429cb750 and its atexit
// destructor 0x142b68ae0.
SettingT<INISettingCollection> bDisableLandTextureLoad("bDisableLandTextureLoad:Display", false);
}   // namespace ns_init_bDisableLandTextureLoad

// @f4 0x1429cb7b0  shared/tesforms/world/TESLand.cpp:544
namespace ns_init_bDrawQuadBorders {
// src: PC_PDB_2019 0x1429cb7b0: bDrawQuadBorders. One definition, two functions: its dynamic initializer 0x1429cb7b0 and its atexit
// destructor 0x142b68b20.
SettingT<INISettingCollection> bDrawQuadBorders("bDrawQuadBorders:Landscape", true);
}   // namespace ns_init_bDrawQuadBorders

// @f4 0x1429cb830  shared/tesforms/world/TESLand.cpp:542
// src: PC_PDB_2019 0x1429cb830: fLandBorderHeightFt. One definition, two functions: its dynamic initializer 0x1429cb830 and its atexit
// destructor 0x142b68b60.
SettingT<INISettingCollection> fLandBorderHeightFt("fLandBorderHeightFt:Landscape", 1.0f);

// @f4 0x1429cb8a0  shared/tesforms/world/TESLand.cpp:538
namespace ns_init_fLandFriction {
// src: PC_PDB_2019 0x1429cb8a0: fLandFriction. One definition, two functions: its dynamic initializer 0x1429cb8a0 and its atexit
// destructor 0x142b68ba0.
SettingT<INISettingCollection> fLandFriction("fLandFriction:Landscape", 2.5f);
}   // namespace ns_init_fLandFriction

// @f4 0x1429cb910  shared/tesforms/world/TESLand.cpp:528
namespace ns_init_fLandTextureTilingMult {
// src: PC_PDB_2019 0x1429cb910: fLandTextureTilingMult. One definition, two functions: its dynamic initializer 0x1429cb910 and its atexit
// destructor 0x142b68be0.
SettingT<INISettingCollection> fLandTextureTilingMult("fLandTextureTilingMult:Landscape", 1.5f);
}   // namespace ns_init_fLandTextureTilingMult

// @f4 0x1429cb980  shared/tesforms/world/TESLand.cpp:543
namespace ns_init_fQuadBorderHeightFt {
// src: PC_PDB_2019 0x1429cb980: fQuadBorderHeightFt. One definition, two functions: its dynamic initializer 0x1429cb980 and its atexit
// destructor 0x142b68c20.
SettingT<INISettingCollection> fQuadBorderHeightFt("fQuadBorderHeightFt:Landscape", 0.5f);
}   // namespace ns_init_fQuadBorderHeightFt

// @f4 0x1429cb9f0  shared/tesforms/world/TESLand.cpp:531
// src: PC_PDB_2019 0x1429cb9f0: fTexturePctThreshold. One definition, two functions: its dynamic initializer 0x1429cb9f0 and its atexit
// destructor 0x142b68c60.
SettingT<INISettingCollection> fTexturePctThreshold("fTexturePctThreshold:Grass", 0.005f);

// @f4 0x1429cba60  shared/tesforms/world/TESLand.cpp:534
namespace ns_init_iLandBorder1B {
// src: PC_PDB_2019 0x1429cba60: iLandBorder1B. One definition, two functions: its dynamic initializer 0x1429cba60 and its atexit
// destructor 0x142b68ca0.
SettingT<INISettingCollection> iLandBorder1B("iLandBorder1B:Landscape", 0);
}   // namespace ns_init_iLandBorder1B

// @f4 0x1429cbac0  shared/tesforms/world/TESLand.cpp:533
namespace ns_init_iLandBorder1G {
// src: PC_PDB_2019 0x1429cbac0: iLandBorder1G. One definition, two functions: its dynamic initializer 0x1429cbac0 and its atexit
// destructor 0x142b68ce0.
SettingT<INISettingCollection> iLandBorder1G("iLandBorder1G:Landscape", 255);
}   // namespace ns_init_iLandBorder1G

// @f4 0x1429cbb20  shared/tesforms/world/TESLand.cpp:532
namespace ns_init_iLandBorder1R {
// src: PC_PDB_2019 0x1429cbb20: iLandBorder1R. One definition, two functions: its dynamic initializer 0x1429cbb20 and its atexit
// destructor 0x142b68d20.
SettingT<INISettingCollection> iLandBorder1R("iLandBorder1R:Landscape", 255);
}   // namespace ns_init_iLandBorder1R

// @f4 0x1429cbb80  shared/tesforms/world/TESLand.cpp:537
// src: PC_PDB_2019 0x1429cbb80: iLandBorder2B. One definition, two functions: its dynamic initializer 0x1429cbb80 and its atexit
// destructor 0x142b68d60.
SettingT<INISettingCollection> iLandBorder2B("iLandBorder2B:Landscape", 0);

// @f4 0x1429cbbe0  shared/tesforms/world/TESLand.cpp:536
namespace ns_init_iLandBorder2G {
// src: PC_PDB_2019 0x1429cbbe0: iLandBorder2G. One definition, two functions: its dynamic initializer 0x1429cbbe0 and its atexit
// destructor 0x142b68da0.
SettingT<INISettingCollection> iLandBorder2G("iLandBorder2G:Landscape", 0);
}   // namespace ns_init_iLandBorder2G

// @f4 0x1429cbc40  shared/tesforms/world/TESLand.cpp:535
namespace ns_init_iLandBorder2R {
// src: PC_PDB_2019 0x1429cbc40: iLandBorder2R. One definition, two functions: its dynamic initializer 0x1429cbc40 and its atexit
// destructor 0x142b68de0.
SettingT<INISettingCollection> iLandBorder2R("iLandBorder2R:Landscape", 0);
}   // namespace ns_init_iLandBorder2R

// @f4 0x1429cbca0  shared/tesforms/world/TESLand.cpp:530
namespace ns_init_iMaxGrassTypesPerTexture {
// src: PC_PDB_2019 0x1429cbca0: iMaxGrassTypesPerTexture. One definition, two functions: its dynamic initializer 0x1429cbca0 and its atexit
// destructor 0x142b68e20.
SettingT<INISettingCollection> iMaxGrassTypesPerTexture("iMaxGrassTypesPerTexure:Grass", 2);
}   // namespace ns_init_iMaxGrassTypesPerTexture

// @f4 0x1429cbd00  shared/tesforms/world/TESLand.cpp:541
// src: PC_PDB_2019 0x1429cbd00: iQuadBorderB. One definition, two functions: its dynamic initializer 0x1429cbd00 and its atexit
// destructor 0x142b68e60.
SettingT<INISettingCollection> iQuadBorderB("iQuadBorderB:Landscape", 255);

// @f4 0x1429cbd60  shared/tesforms/world/TESLand.cpp:540
namespace ns_init_iQuadBorderG {
// src: PC_PDB_2019 0x1429cbd60: iQuadBorderG. One definition, two functions: its dynamic initializer 0x1429cbd60 and its atexit
// destructor 0x142b68ea0.
SettingT<INISettingCollection> iQuadBorderG("iQuadBorderG:Landscape", 255);
}   // namespace ns_init_iQuadBorderG

// @f4 0x1429cbdc0  shared/tesforms/world/TESLand.cpp:539
namespace ns_init_iQuadBorderR {
// src: PC_PDB_2019 0x1429cbdc0: iQuadBorderR. One definition, two functions: its dynamic initializer 0x1429cbdc0 and its atexit
// destructor 0x142b68ee0.
SettingT<INISettingCollection> iQuadBorderR("iQuadBorderR:Landscape", 0);
}   // namespace ns_init_iQuadBorderR

// @f4 0x142b68aa0
namespace ns_atexit_bCurrentCellOnly {
// src: PC_PDB_2019 0x1429cb6f0: bCurrentCellOnly. One definition, two functions: its dynamic initializer 0x1429cb6f0 and its atexit
// destructor 0x142b68aa0.
SettingT<INISettingCollection> bCurrentCellOnly("bCurrentCellOnly:Landscape", false);
}   // namespace ns_atexit_bCurrentCellOnly

// @f4 0x142b68ae0
// src: PC_PDB_2019 0x1429cb750: bDisableLandTextureLoad. One definition, two functions: its dynamic initializer 0x1429cb750 and its atexit
// destructor 0x142b68ae0.
SettingT<INISettingCollection> bDisableLandTextureLoad("bDisableLandTextureLoad:Display", false);

// @f4 0x142b68b20
namespace ns_atexit_bDrawQuadBorders {
// src: PC_PDB_2019 0x1429cb7b0: bDrawQuadBorders. One definition, two functions: its dynamic initializer 0x1429cb7b0 and its atexit
// destructor 0x142b68b20.
SettingT<INISettingCollection> bDrawQuadBorders("bDrawQuadBorders:Landscape", true);
}   // namespace ns_atexit_bDrawQuadBorders

// @f4 0x142b68b60
namespace ns_atexit_fLandBorderHeightFt {
// src: PC_PDB_2019 0x1429cb830: fLandBorderHeightFt. One definition, two functions: its dynamic initializer 0x1429cb830 and its atexit
// destructor 0x142b68b60.
SettingT<INISettingCollection> fLandBorderHeightFt("fLandBorderHeightFt:Landscape", 1.0f);
}   // namespace ns_atexit_fLandBorderHeightFt

// @f4 0x142b68ba0
namespace ns_atexit_fLandFriction {
// src: PC_PDB_2019 0x1429cb8a0: fLandFriction. One definition, two functions: its dynamic initializer 0x1429cb8a0 and its atexit
// destructor 0x142b68ba0.
SettingT<INISettingCollection> fLandFriction("fLandFriction:Landscape", 2.5f);
}   // namespace ns_atexit_fLandFriction

// @f4 0x142b68be0
// src: PC_PDB_2019 0x1429cb910: fLandTextureTilingMult. One definition, two functions: its dynamic initializer 0x1429cb910 and its atexit
// destructor 0x142b68be0.
SettingT<INISettingCollection> fLandTextureTilingMult("fLandTextureTilingMult:Landscape", 1.5f);

// @f4 0x142b68c20
namespace ns_atexit_fQuadBorderHeightFt {
// src: PC_PDB_2019 0x1429cb980: fQuadBorderHeightFt. One definition, two functions: its dynamic initializer 0x1429cb980 and its atexit
// destructor 0x142b68c20.
SettingT<INISettingCollection> fQuadBorderHeightFt("fQuadBorderHeightFt:Landscape", 0.5f);
}   // namespace ns_atexit_fQuadBorderHeightFt

// @f4 0x142b68c60
namespace ns_atexit_fTexturePctThreshold {
// src: PC_PDB_2019 0x1429cb9f0: fTexturePctThreshold. One definition, two functions: its dynamic initializer 0x1429cb9f0 and its atexit
// destructor 0x142b68c60.
SettingT<INISettingCollection> fTexturePctThreshold("fTexturePctThreshold:Grass", 0.005f);
}   // namespace ns_atexit_fTexturePctThreshold

// @f4 0x142b68ca0
namespace ns_atexit_iLandBorder1B {
// src: PC_PDB_2019 0x1429cba60: iLandBorder1B. One definition, two functions: its dynamic initializer 0x1429cba60 and its atexit
// destructor 0x142b68ca0.
SettingT<INISettingCollection> iLandBorder1B("iLandBorder1B:Landscape", 0);
}   // namespace ns_atexit_iLandBorder1B

// @f4 0x142b68ce0
// src: PC_PDB_2019 0x1429cbac0: iLandBorder1G. One definition, two functions: its dynamic initializer 0x1429cbac0 and its atexit
// destructor 0x142b68ce0.
SettingT<INISettingCollection> iLandBorder1G("iLandBorder1G:Landscape", 255);

// @f4 0x142b68d20
namespace ns_atexit_iLandBorder1R {
// src: PC_PDB_2019 0x1429cbb20: iLandBorder1R. One definition, two functions: its dynamic initializer 0x1429cbb20 and its atexit
// destructor 0x142b68d20.
SettingT<INISettingCollection> iLandBorder1R("iLandBorder1R:Landscape", 255);
}   // namespace ns_atexit_iLandBorder1R

// @f4 0x142b68d60
namespace ns_atexit_iLandBorder2B {
// src: PC_PDB_2019 0x1429cbb80: iLandBorder2B. One definition, two functions: its dynamic initializer 0x1429cbb80 and its atexit
// destructor 0x142b68d60.
SettingT<INISettingCollection> iLandBorder2B("iLandBorder2B:Landscape", 0);
}   // namespace ns_atexit_iLandBorder2B

// @f4 0x142b68da0
namespace ns_atexit_iLandBorder2G {
// src: PC_PDB_2019 0x1429cbbe0: iLandBorder2G. One definition, two functions: its dynamic initializer 0x1429cbbe0 and its atexit
// destructor 0x142b68da0.
SettingT<INISettingCollection> iLandBorder2G("iLandBorder2G:Landscape", 0);
}   // namespace ns_atexit_iLandBorder2G

// @f4 0x142b68de0
// src: PC_PDB_2019 0x1429cbc40: iLandBorder2R. One definition, two functions: its dynamic initializer 0x1429cbc40 and its atexit
// destructor 0x142b68de0.
SettingT<INISettingCollection> iLandBorder2R("iLandBorder2R:Landscape", 0);

// @f4 0x142b68e20
namespace ns_atexit_iMaxGrassTypesPerTexture {
// src: PC_PDB_2019 0x1429cbca0: iMaxGrassTypesPerTexture. One definition, two functions: its dynamic initializer 0x1429cbca0 and its atexit
// destructor 0x142b68e20.
SettingT<INISettingCollection> iMaxGrassTypesPerTexture("iMaxGrassTypesPerTexure:Grass", 2);
}   // namespace ns_atexit_iMaxGrassTypesPerTexture

// @f4 0x142b68e60
namespace ns_atexit_iQuadBorderB {
// src: PC_PDB_2019 0x1429cbd00: iQuadBorderB. One definition, two functions: its dynamic initializer 0x1429cbd00 and its atexit
// destructor 0x142b68e60.
SettingT<INISettingCollection> iQuadBorderB("iQuadBorderB:Landscape", 255);
}   // namespace ns_atexit_iQuadBorderB

// @f4 0x142b68ea0
namespace ns_atexit_iQuadBorderG {
// src: PC_PDB_2019 0x1429cbd60: iQuadBorderG. One definition, two functions: its dynamic initializer 0x1429cbd60 and its atexit
// destructor 0x142b68ea0.
SettingT<INISettingCollection> iQuadBorderG("iQuadBorderG:Landscape", 255);
}   // namespace ns_atexit_iQuadBorderG

// @f4 0x142b68ee0
// src: PC_PDB_2019 0x1429cbdc0: iQuadBorderR. One definition, two functions: its dynamic initializer 0x1429cbdc0 and its atexit
// destructor 0x142b68ee0.
SettingT<INISettingCollection> iQuadBorderR("iQuadBorderR:Landscape", 0);

// @f4 0x142b68f20
namespace ns_atexit_sLandFactory {
// Destroys the global ConcreteFormFactory<TESObjectLAND, 75>: clears the factory slot of form type 75 (0x4b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectLAND;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESObjectLAND (form type 75).
extern ConcreteFormFactory<TESObjectLAND, 75> sLandFactory;

// Destroys the global factory at shutdown.
void atexit_sLandFactory()
{
    sLandFactory.ConcreteFormFactory<TESObjectLAND, 75>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sLandFactory
