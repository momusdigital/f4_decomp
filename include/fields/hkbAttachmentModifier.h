#pragma once
// The members of hkbAttachmentModifier by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbAttachmentModifier
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_variableBindingSet_m_pntr;   // 0x10
    void *m_cachedBindables_m_data;   // 0x18
    int m_cachedBindables_m_size;   // 0x20
    int m_cachedBindables_m_capacityAndFlags;   // 0x24
    char m_areBindablesCached_m_bool;   // 0x28
    char m_hasEnableChanged_m_bool;   // 0x29
    char pad2a[0x6];
    unsigned __int64 m_userData;   // 0x30
    void *m_name_m_stringAndFlag;   // 0x38
    unsigned short m_id;   // 0x40
    signed char m_cloneState_m_storage;   // 0x42
    unsigned char m_type_m_storage;   // 0x43
    char pad44[0x4];
    void *m_nodeInfo;   // 0x48
    char m_enable_m_bool;   // 0x50
    char pad51[0x7];
    int m_sendToAttacherOnAttach_m_id;   // 0x58
    char pad5c[0x4];
    void *m_sendToAttacherOnAttach_m_payload;   // 0x60
    int m_sendToAttacheeOnAttach_m_id;   // 0x68
    char pad6c[0x4];
    void *m_sendToAttacheeOnAttach_m_payload;   // 0x70
    int m_sendToAttacherOnDetach_m_id;   // 0x78
    char pad7c[0x4];
    void *m_sendToAttacherOnDetach_m_payload;   // 0x80
    int m_sendToAttacheeOnDetach_m_id;   // 0x88
    char pad8c[0x4];
    void *m_sendToAttacheeOnDetach_m_payload;   // 0x90
    void *m_attachmentSetup_m_pntr;   // 0x98
    void *m_attacherHandle;   // 0xa0
    void *m_attacheeHandle;   // 0xa8
    int m_attacheeLayer;   // 0xb0
    char padb4[0x4];
    void *m_attacheeRB_m_pntr;   // 0xb8
    unsigned char m_oldMotionType_m_storage;   // 0xc0
    char padc1[0x3];
    int m_oldFilterInfo;   // 0xc4
    void *m_attachment;   // 0xc8
};
}
