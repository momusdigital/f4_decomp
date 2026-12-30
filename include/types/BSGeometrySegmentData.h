// BSGeometrySegmentData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class BSFixedString;
class BSGeometrySegmentFlagData;
class NiRTTI;
class NiStream;

class NiCloningProcess;
class NiObject;
class BSGeometrySegmentData : public NiObject
{
public:
    virtual ~BSGeometrySegmentData();
    virtual const NiRTTI *GetRTTI() const;
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);
    void CopyFrom(const BSGeometrySegmentData &);
    void AdjustSegmentData(const unsigned int, const unsigned int, const unsigned int, const bool);
    bool IsValid() const;
    void EnableAllSegments();
    void DisableAllSegments();
    unsigned int GetNumSegments() const;
    void SetSegmentData(const unsigned int, const unsigned int, const unsigned int, const unsigned int);
    void SetSegmentEmpty(const unsigned int, const unsigned int);
    void SetAllSegmentsEmpty(const unsigned int);
    void SetSegmentDisableCount(const unsigned int, const unsigned int, const unsigned char);
    void EnableSegment(const unsigned int, const unsigned int, bool);
    void DisableSegment(const unsigned int, const unsigned int, bool);
    bool GetSegmentEnabled(const unsigned int, const unsigned int) const;
    bool GetSegmentEmpty(const unsigned int, const unsigned int) const;
    unsigned int GetStartIndex(const unsigned int, const unsigned int) const;
    unsigned int GetNumPrimitives(const unsigned int, const unsigned int) const;
    unsigned int GetSubSegmentCount(const unsigned int) const;
    unsigned int GetUserIndex(const unsigned int, const unsigned int) const;
    unsigned int GetSubSegmentIndex(const unsigned int, const unsigned int) const;
    bool IsSubSegmentCuttable(const unsigned int, const unsigned int) const;
    unsigned int GetSegmentIDFromTriIndex(unsigned int);
    bool ClampTotalNumPrimitives(unsigned int);
    void CalculateTotalNumPrimitives();
    void SetValidCutOffset(const unsigned int, const unsigned int, const unsigned int, const float) const;
    float FindClosestValidCutOffset(const unsigned int, const BSFixedString &, const float) const;
    unsigned int FindFirstEmptyCutOffsetEntry(const unsigned int, const unsigned int);
    void UpdateDrawData();
    void AddRangeToDrawData(const unsigned int, const unsigned int);
    void MergeOverlappingDraws();
    void SetSegToZeroMap(unsigned int);
    void StoreSegmentState(BSGeometrySegmentFlagData &);
    void Init(const unsigned int, unsigned int);
    void RemoveEmptySubSegments();

    __declspec(align(8)) uint8_t spSharedData[0x8];   // BSTSmartPointer<BSGeometrySegmentSharedData,BSTSmartPointerIntrusiveRefCount>, 0x10
    void *pSegments;   // BSGeometrySegmentData::Segment *, 0x18
    void *pSegmentDrawData;   // BSGeometrySegmentData::DrawData *, 0x20
    unsigned int uiNumDraws;   // 0x28
    unsigned int uiNumSegments;   // 0x2c
    unsigned int uiTotalNumSegments;   // 0x30
    unsigned int uiTotalNumPrimitives;   // 0x34
    unsigned int uiSegToZeroMap;   // 0x38
    bool bSegmentsChanged;   // 0x3c
    bool bIgnoreSegments;   // 0x3d

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSGeometrySegmentData *, NiCloningProcess &);
    static NiObject *CreateObject();
    unsigned int QTotalNumPrimitives() const;
    bool QProcessedCutOffsets() const;
    float GetValidCutOffset(const unsigned int, const unsigned int, const unsigned int) const;
    void ClearDrawData();
    void AddSegmentToDrawDataIfEnabled(const unsigned int);
    unsigned int QNumDraws() const;
};   // 0x40
