// BSGeometry: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiBound.h"
#include "NiPointer.h"

class BSCombinedTriShape;
class BSGeometrySegmentData;
class BSMergeInstancedTriShape;
class BSMultiIndexTriShape;
class BSShaderProperty;
class NiAlphaProperty;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiProperty;
class NiRTTI;
class NiShadeProperty;
class NiStream;
class NiUpdateData;

class BSGeometry : public NiAVObject
{
public:
    virtual ~BSGeometry();
    virtual void UpdatePropertyControllers(NiUpdateData &);
    virtual BSGeometrySegmentData *GetSegmentData() const;
    virtual void SetSegmentData(BSGeometrySegmentData *);
    virtual void *GetCustomIndexBuffer() const;
    virtual BSCombinedTriShape *IsBSCombinedTriShape();
    virtual BSMergeInstancedTriShape *IsBSMergeInstancedTriShape();
    virtual BSMultiIndexTriShape *IsMultiIndexTriShape();
    virtual unsigned int GetRenderableTris(unsigned int);
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(BSGeometry *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void SetSelectiveUpdateFlags(bool &, bool, bool &);
    virtual void UpdateDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateWorldBound();
    virtual void OnVisible(NiCullingProcess &);
    virtual void ProcessClone(NiCloningProcess &);
    virtual void PostLinkObject(NiStream &);
    virtual void UpdateTransforms(NiUpdateData &);
    virtual void UpdateWorldData(NiUpdateData *);
    virtual BSGeometry *IsGeometry();
    void SetSkinInstance(void *);
    BSShaderProperty *QShaderProperty() const;
    NiProperty *QProperty(unsigned int) const;
    virtual void AttachProperty(NiAlphaProperty *);
    void AttachProperty(NiShadeProperty *);
    void SetProperty(NiShadeProperty *);
    void *QRendererData() const;
    void SetRendererData(void *);
    void SetVertexDesc(unsigned __int64);
    unsigned __int64 GetVertexDesc() const;
    static unsigned int CalculateVertexSize(unsigned __int64);
    static unsigned int CalculateVertexSize1(unsigned __int64);
    static unsigned int CalculateVertexAttributeOffset(unsigned __int64, int);
    static unsigned int CalculateVertexAttributeStreamExt(unsigned __int64, int);
    static void SetVertexAttributeOffset(unsigned __int64 &, int, unsigned int);
    static void SetVertexAttributeStream(unsigned __int64 &, int, unsigned int);
    static void SetVertexSize(unsigned __int64 &, unsigned int);
    unsigned int GetVertexAttributeOffset(int);
    unsigned int GetVertexSize() const;
    static bool HasVertexAttribute(unsigned __int64, int);

    NiBound kModelBound;   // 0x120
    NiPointer<NiProperty> spProperties[2];   // 0x130
    __declspec(align(8)) uint8_t spSkinInstance[0x8];   // NiPointer<BSSkin::Instance>, 0x140
    void *pRendererData;   // 0x148
    unsigned __int64 uiVertexDesc;   // 0x150
    unsigned char ucType;   // 0x158
    bool Registered;   // 0x159

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetNeedsCustomRender(bool);
    void *QSkinInstance() const;
    NiShadeProperty *QNiShadeProperty() const;
};   // 0x160
