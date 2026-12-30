#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkClassEnum.h"

class hkOArchive {
public:
  hkOArchive(hkStreamWriter *, hkBool);
  virtual ~hkOArchive();
  hkStreamWriter *m_writer;
  char archiveState[16];
};
class hkClass {
  const char *m_name;
  const hkClass *m_parent;
  int m_objectSize, m_numImplementedInterfaces;
  const hkClassEnum *m_declaredEnums;
  int m_numDeclaredEnums;
  const hkClassMember *m_declaredMembers;
  int m_numDeclaredMembers;

public:
  void writeSignature(hkStreamWriter *) const;
};
inline int hkClassMember::getCstyleArraySize() const { return m_cArraySize; }
extern const hkClass *hkClass_getParent(const hkClass *);
extern const hkClassEnum &hkClassMember_getEnumClass(const hkClassMember *);
extern int hkString_strLen(const char *);
extern void hkOArchive_write32(hkOArchive *, unsigned);
extern void hkOArchive_write16(hkOArchive *, unsigned short);
extern int hkOArchive_writeRaw(hkOArchive *, const void *, int);
// src: PC_PDB_2019 0x1414ffff0
void hkClass::writeSignature(hkStreamWriter *w) const {
  hkOArchive oa(w, false);
  hkOArchive_write32(&oa, m_numImplementedInterfaces);
  for (int i = 0; i < m_numDeclaredEnums; ++i)
    m_declaredEnums[i].writeSignature(w);
  hkOArchive_write32(&oa, m_numDeclaredEnums);
  for (int i = 0; i < m_numDeclaredMembers; ++i) {
    const hkClassMember &original = m_declaredMembers[i];
    hkClassMember m = original;

    if (m.getType() == hkClassMember::TYPE_ENUM ||
        m.getType() == hkClassMember::TYPE_FLAGS) {
      m.getFlags().xorWith(
          hkClassMember::getClassMemberTypeProperties(m.getSubType()).m_size
          << 3);
      m.setSubType(hkClassMember::TYPE_VOID);
    }
    unsigned short ignoredSubtype = 0;
    if (m.getFlags().get() & hkClassMember::SERIALIZE_IGNORED) {
      m.getFlags().xorWith(hkClassMember::SERIALIZE_IGNORED);
      if (m.getSubType() != hkClassMember::TYPE_VOID)
        ignoredSubtype = m.getSubType();
      m.setSubType(m.getType());
      m.setType(hkClassMember::TYPE_ZERO);
    }
    if (m.hasClass() && original.getType() != hkClassMember::TYPE_POINTER &&
        original.getSubType() != hkClassMember::TYPE_POINTER) {
      for (const hkClass *c = original.getClass(); c; c = hkClass_getParent(c))
        c->writeSignature(w);
    }
    if (m.hasEnumClass())
      hkClassMember_getEnumClass(&original).writeSignature(w);
    hkOArchive_writeRaw(&oa, m.getName(), hkString_strLen(m.getName()));
    hkOArchive_write16(&oa, m.getType());
    hkOArchive_write16(&oa, m.getSubType());
    if (ignoredSubtype)
      hkOArchive_write16(&oa, ignoredSubtype);
    hkOArchive_write16(&oa, m.getCstyleArraySize());
    hkOArchive_write16(&oa, m.getFlags().get());
  }
  hkOArchive_write32(&oa, m_numDeclaredMembers);
}
