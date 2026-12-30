// hkTrackerLayoutCalculator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hkResult;
struct hkSubString;
class hkTrackerLayoutHandler;
struct hkTrackerLayoutTypeInfo;
class hkTrackerTypeLayout;
class hkTrackerTypeTreeCache;
class hkTrackerTypeTreeNode;

class hkBool;
class hkTrackerLayoutCalculator : public hkReferencedObject
{
public:
    virtual ~hkTrackerLayoutCalculator();
    void addHandler(const char *, hkTrackerLayoutHandler *);
    hkTrackerLayoutHandler *getHandler(const hkSubString &) const;
    const hkTrackerTypeLayout *getLayout(const hkTrackerTypeTreeNode *);
    void setLayout(const hkTrackerTypeTreeNode *, const hkTrackerTypeLayout *);
    void clear();
    unsigned __int64 calcTypeSize(const hkTrackerTypeTreeNode *);
    void setTypeSize(const hkTrackerTypeTreeNode *, unsigned __int64);
    void flattenTypes();
    hkResult calcTypeInfo(const hkTrackerTypeTreeNode *, hkTrackerLayoutTypeInfo &);
    hkTrackerTypeTreeCache *getTypeCache() const;
    static unsigned __int64 calcBasicAlignment(int);
    static unsigned __int64 calcBasicSize(int);
    const hkTrackerTypeLayout *_getLayout(const hkTrackerTypeTreeNode *) const;
    unsigned __int64 _calcTypeSizeFromMember(const hkTrackerTypeTreeNode *);

    __declspec(align(8)) uint8_t m_layoutMap[0x10];   // hkPointerMap<hkTrackerTypeTreeNode const *,hkTrackerTypeLayout const *,hkContainerHeapAllo, 0x10
    __declspec(align(8)) uint8_t m_reportedType[0x10];   // hkPointerMap<hkTrackerTypeTreeNode const *,int,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_typeCache[0x8];   // hkRefPtr<hkTrackerTypeTreeCache>, 0x30
    __declspec(align(8)) uint8_t m_handlers[0x18];   // hkStorageStringMap<hkTrackerLayoutHandler *,hkContainerHeapAllocator>, 0x38
    __declspec(align(8)) uint8_t m_sizeMap[0x10];   // hkPointerMap<hkTrackerTypeTreeNode const *,unsigned __int64,hkContainerHeapAllocator>, 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkBool isDerived(const hkSubString &, const hkSubString &) const;
};   // 0x60
