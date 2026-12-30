#include "hkPlanarPrelude.h"
#include "types/hkClass.h"

extern "C" void hkError_messageWarning(int id, const char* description, const char* file, int line);
extern "C" const char* hkString_strChr(const char* s, int c);
extern "C" void hkString_memCpy(void* dst, const void* src, int n);


class hkClassMemberAccessor {
public:
    void* m_address;
    const hkClassMember* m_member;

    hkClassMemberAccessor() {}
    hkClassMemberAccessor(void* object, const hkClassMember* member);
};

class hkResourceHandle {
public:
    struct DefaultValue {
        hkStringPtr m_memberName;
        hkStringPtr m_defaultValue;
    };

    struct DefaultValueAccessor {
        const char* m_name;
        const char* m_value;
        hkClassMemberAccessor m_accessor;
    };

    hkUint8 m_pad0[0x10];
    hkRefVariant m_variant;                 // +0x10
    void* m_padVariant;                     // +0x18
    hkArray<DefaultValue> m_defaultValues;  // +0x20

    void getDefaultValues(hkArray<DefaultValueAccessor>& out) const;
};

void hkResourceHandle::getDefaultValues(hkArray<DefaultValueAccessor>& linksOut) const {
    linksOut.clear();
    linksOut.reserve(m_defaultValues.getSize());

    for (int i = 0; i < m_defaultValues.getSize(); ++i) {
        DefaultValueAccessor& acc = *linksOut.expandByUnchecked(1);
        const char* memberName = m_defaultValues[i].m_memberName.cString();
        void* obj = m_variant.val();
        const hkClass* klass = m_variant.getClass();

        const char* dot = hkString_strChr(memberName, '.');
        while (dot) {
            char buffer[512];
            int len = (int)(dot - memberName);
            hkString_memCpy(buffer, memberName, len);
            buffer[len] = 0;
            memberName += len + 1;

            const hkClassMember* m = klass->getMemberByName(buffer);
            if (!m) {
                goto not_found;
            }
            if (m->getType() != hkClassMember::TYPE_STRUCT) {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, 512);
                ostr << "Member is not of type struct : " << buffer;
                hkError_messageWarning(0xf032edfe, assertBuf, "ResourceDatabase\\hkResourceHandle.cpp", 0x80);
                goto not_found;
            }
            klass = m->getClass();
            obj = (char*)obj + m->getOffset();
            dot = hkString_strChr(memberName, '.');
        }

        const hkClassMember* m = klass->getMemberByName(memberName);
        if (m) {
            acc.m_name = memberName;
            acc.m_accessor = hkClassMemberAccessor(obj, m);
            acc.m_value = m_defaultValues[i].m_defaultValue.cString();
            continue;
        }
not_found:
        linksOut.popBack();
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, 512);
            ostr << "Cannot find member : " << memberName;
            hkError_messageWarning(0xf032edf1, assertBuf, "ResourceDatabase\\hkResourceHandle.cpp", 0x92);
        }
    }
}
