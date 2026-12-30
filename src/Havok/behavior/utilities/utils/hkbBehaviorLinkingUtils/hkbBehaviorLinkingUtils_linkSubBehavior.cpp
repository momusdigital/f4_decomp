#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbVariableBounds.h"

class hkbSymbolLinker;

class hkbSymbolIdMap : public hkReferencedObject {
public:
    hkbSymbolIdMap() {}

    virtual int getExternal(int internal) const;
    virtual int getInternal(int external) const;

    hkArray<int> m_internalToExternalMap;             // 10
    hkPointerMap<int, int> m_externalToInternalMap;   // 20
};

class hkbVariableValue {
public:
    template <typename T> __forceinline T get() const { return *&m_value; }
    template <typename T> __forceinline void set(T value) { *&m_value = value; }

private:
    int m_value;
};


namespace hkTrait {
template <> struct IsPodType<hkbVariableValue> : public TypeIsPod {};
template <> struct IsPodType<hkbVariableBounds> : public TypeIsPod {};
}

struct hkbRoleAttribute {
    hkInt16 m_role;
    hkInt16 m_flags;
};

class hkbVariableInfo {
public:
    enum VariableType {
        VARIABLE_TYPE_INVALID = -1,
        VARIABLE_TYPE_BOOL,
        VARIABLE_TYPE_INT8,
        VARIABLE_TYPE_INT16,
        VARIABLE_TYPE_INT32,
        VARIABLE_TYPE_REAL,
        VARIABLE_TYPE_POINTER,
        VARIABLE_TYPE_VECTOR3,
        VARIABLE_TYPE_VECTOR4,
        VARIABLE_TYPE_QUATERNION,
    };

    hkbRoleAttribute m_role;                  // 0
    hkEnum<VariableType, hkInt8> m_type;      // 4
};

class hkbEventInfo {
public:
    __forceinline hkbEventInfo() : m_flags(0) {}

    hkUint32 m_flags;
};

class hkbVariableValueSet : public hkReferencedObject {
public:
    template <typename T> __forceinline T getWord(int variableIndex) const
    {
        const hkbVariableValue& varValue = m_wordVariableValues[variableIndex];
        return varValue.get<T>();
    }
    template <typename T> __forceinline const T& getQuad(int variableIndex) const
    {
        const hkbVariableValue& varValue = m_wordVariableValues[variableIndex];
        int quadIndex = varValue.get<int>();
        return *(m_quadVariableValues.begin() + quadIndex);
    }
    __forceinline hkReferencedObject* getObject(int variableIndex) const
    {
        const hkbVariableValue& varValue = m_wordVariableValues[variableIndex];
        int variantIndex = varValue.get<int>();
        return m_variantVariableValues[variantIndex].val();
    }
    template <typename T> __forceinline int addWord(T value)
    {
        hkbVariableValue v;
        v.set<T>(value);
        int index = m_wordVariableValues.getSize();
        m_wordVariableValues.pushBack(v);
        return index;
    }
    template <typename T> __forceinline int addQuad(const T& value)
    {
        int quadIndex = m_quadVariableValues.getSize();
        hkbVariableValue v;
        v.set<int>(quadIndex);
        int index = m_wordVariableValues.getSize();
        m_wordVariableValues.pushBack(v);
        m_quadVariableValues.setSize(quadIndex + 1);
        hkVector4f& valueVector4 = m_quadVariableValues[quadIndex];
        T& valueT = reinterpret_cast<T&>(valueVector4);
        valueT = value;
        return index;
    }
    int addObject(hkReferencedObject* obj);

    hkArray<hkbVariableValue> m_wordVariableValues;                     // 10
    hkArray<hkVector4f> m_quadVariableValues;                           // 20
    hkArray<hkRefPtr<hkReferencedObject> > m_variantVariableValues;     // 30
};

class hkbBehaviorGraphStringData : public hkReferencedObject {
public:
    hkArray<hkStringPtr> m_eventNames;               // 10
    hkArray<hkStringPtr> m_attributeNames;           // 20
    hkArray<hkStringPtr> m_variableNames;            // 30
    hkArray<hkStringPtr> m_characterPropertyNames;   // 40
};

class hkbBehaviorGraphData : public hkReferencedObject {
public:
    __forceinline hkbBehaviorGraphStringData* getStringData() { return m_stringData; }
    __forceinline hkbEventInfo getEventInfo(int eventId)
    {
        if (eventId < m_eventInfos.getSize()) {
            return m_eventInfos[eventId];
        } else {
            return hkbEventInfo();
        }
    }

    hkArray<hkFloat32> m_attributeDefaults;                 // 10
    hkArray<hkbVariableInfo> m_variableInfos;               // 20
    hkArray<hkbVariableInfo> m_characterPropertyInfos;      // 30
    hkArray<hkbEventInfo> m_eventInfos;                     // 40
    hkArray<hkbVariableBounds> m_variableBounds;            // 50
    hkbVariableValueSet* m_variableInitialValues;           // 60
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;      // 68
};

class hkbBehaviorGraph {
public:
    void setAttributeIdMap(hkbSymbolIdMap* attributeIdMap);
    void setVariableIdMap(hkbSymbolIdMap* variableIdMap);

    __forceinline int getInternalEventId(int externalEventId) const
    {
        if (m_eventIdMap == 0) {
            return externalEventId;
        } else {
            return m_eventIdMap->getInternal(externalEventId);
        }
    }

    __forceinline hkbBehaviorGraphData* getData() const { return m_data; }

    char m_pad0[0xc8];
    hkbBehaviorGraphData* m_data;                 // c8
    char m_pad1[0xf0 - 0xd0];
    hkbSymbolIdMap* m_eventIdMap;                 // f0
    hkbSymbolIdMap* m_attributeIdMap;             // f8
    hkbSymbolIdMap* m_variableIdMap;              // 100
    hkbSymbolIdMap* m_characterPropertyIdMap;     // 108
    char m_pad2[0x1ab - 0x110];
    hkBool m_isLinked;                            // 1ab
};

class hkbBehaviorLinkingUtils {
public:
    static void __cdecl linkBehaviorAttributes(hkbBehaviorGraph& behavior, hkbSymbolLinker& attributeLinker);
    static void __cdecl linkBehaviorVariables(hkbBehaviorGraph& behavior, hkbSymbolLinker& variableLinker);
    static void __cdecl linkBehaviorEvents(hkbBehaviorGraph& behavior, hkbSymbolLinker& eventLinker);
    static void __cdecl linkBehaviorCharacterProperties(hkbBehaviorGraph& behavior,
                                                        hkbSymbolLinker& characterPropertyLinker);
    static void __cdecl allocateBehaviorDataAndStringData(hkbBehaviorGraph& behavior);

private:
    static void __cdecl linkSubBehavior(hkbBehaviorGraph& rootBehavior, hkbBehaviorGraph& subBehavior,
                                        hkbSymbolLinker* attributeLinker, hkbSymbolLinker* variableLinker,
                                        hkbSymbolLinker* eventLinker, hkbSymbolLinker* characterPropertyLinker);
};

// src: PC_PDB_2019 0x1418b4600
void __cdecl hkbBehaviorLinkingUtils::linkSubBehavior(hkbBehaviorGraph& rootBehavior, hkbBehaviorGraph& subBehavior,
                                                      hkbSymbolLinker* attributeLinker,
                                                      hkbSymbolLinker* variableLinker, hkbSymbolLinker* eventLinker,
                                                      hkbSymbolLinker* characterPropertyLinker)
{
    int i = 0;

    subBehavior.m_isLinked = true;

    if (attributeLinker != 0) {
        linkBehaviorAttributes(subBehavior, *attributeLinker);

        hkbSymbolIdMap* subMap = subBehavior.m_attributeIdMap;
        for (i = 0; i < subMap->m_internalToExternalMap.getSize(); i++) {
            int externalId = subMap->getExternal(i);

            // add the attributes that the root behavior does not have yet
            if ((rootBehavior.m_attributeIdMap == 0) ||
                (rootBehavior.m_attributeIdMap->getInternal(externalId) == -1)) {
                allocateBehaviorDataAndStringData(rootBehavior);

                rootBehavior.m_data->m_attributeDefaults.pushBack(subBehavior.m_data->m_attributeDefaults[i]);
                rootBehavior.m_data->m_stringData->m_attributeNames.pushBack(
                    subBehavior.m_data->m_stringData->m_attributeNames[i]);

                if (rootBehavior.m_attributeIdMap == 0) {
                    hkbSymbolIdMap* map = new hkbSymbolIdMap();
                    rootBehavior.setAttributeIdMap(map);
                    map->removeReference();
                }

                rootBehavior.m_attributeIdMap->m_internalToExternalMap.pushBack(externalId);
                rootBehavior.m_attributeIdMap->m_externalToInternalMap.insert(
                    externalId, rootBehavior.m_attributeIdMap->m_internalToExternalMap.getSize() - 1);
            }
        }
    }

    if (variableLinker != 0) {
        linkBehaviorVariables(subBehavior, *variableLinker);

        hkbSymbolIdMap* subMap = subBehavior.m_variableIdMap;
        for (i = 0; i < subMap->m_internalToExternalMap.getSize(); i++) {
            int externalId = subMap->getExternal(i);

            if ((rootBehavior.m_variableIdMap == 0) ||
                (rootBehavior.m_variableIdMap->getInternal(externalId) == -1)) {
                allocateBehaviorDataAndStringData(rootBehavior);

                const hkbVariableInfo& info = subBehavior.m_data->m_variableInfos[i];
                rootBehavior.m_data->m_variableInfos.pushBack(info);
                rootBehavior.m_data->m_stringData->m_variableNames.pushBack(
                    subBehavior.m_data->m_stringData->m_variableNames[i]);

                // copy the initial value
                const hkbVariableValueSet* subValues = subBehavior.m_data->m_variableInitialValues;
                hkbVariableValueSet* rootValues = rootBehavior.m_data->m_variableInitialValues;
                if (info.m_type < hkbVariableInfo::VARIABLE_TYPE_POINTER) {
                    rootValues->addWord(subValues->getWord<int>(i));
                } else if (info.m_type == hkbVariableInfo::VARIABLE_TYPE_POINTER) {
                    rootValues->addObject(subValues->getObject(i));
                } else {
                    rootValues->addQuad(subValues->getQuad<hkVector4f>(i));
                }

                if (subBehavior.m_data->m_variableBounds.getSize() > i) {
                    rootBehavior.m_data->m_variableBounds.pushBack(subBehavior.m_data->m_variableBounds[i]);
                }

                if (rootBehavior.m_variableIdMap == 0) {
                    hkbSymbolIdMap* map = new hkbSymbolIdMap();
                    rootBehavior.setVariableIdMap(map);
                    map->removeReference();
                }

                rootBehavior.m_variableIdMap->m_internalToExternalMap.pushBack(externalId);
                rootBehavior.m_variableIdMap->m_externalToInternalMap.insert(
                    externalId, rootBehavior.m_variableIdMap->m_internalToExternalMap.getSize() - 1);
            }
        }
    }

    if (eventLinker != 0) {
        linkBehaviorEvents(subBehavior, *eventLinker);

        hkbSymbolIdMap* subMap = subBehavior.m_eventIdMap;
        for (i = 0; (subMap != 0) && (i < subMap->m_internalToExternalMap.getSize()); i++) {
            int externalId = subMap->getExternal(i);

            if (rootBehavior.getInternalEventId(externalId) == -1) {
                allocateBehaviorDataAndStringData(rootBehavior);

                rootBehavior.m_data->m_stringData->m_eventNames.pushBack(
                    subBehavior.m_data->m_stringData->m_eventNames[i]);

                // older assets may have fewer event infos than events
                rootBehavior.m_data->m_eventInfos.pushBack(subBehavior.m_data->getEventInfo(i));

                hkbSymbolIdMap* rootMap = rootBehavior.m_eventIdMap;
                if (rootMap != 0) {
                    rootMap->m_internalToExternalMap.pushBack(externalId);
                    rootMap->m_externalToInternalMap.insert(externalId,
                                                            rootMap->m_internalToExternalMap.getSize() - 1);
                }
            }
        }
    }

    if (characterPropertyLinker != 0) {
        linkBehaviorCharacterProperties(subBehavior, *characterPropertyLinker);

        hkbSymbolIdMap* subMap = subBehavior.m_characterPropertyIdMap;
        for (i = 0; (subMap != 0) && (i < subMap->m_internalToExternalMap.getSize()); i++) {
            int externalId = subMap->getExternal(i);

            if ((rootBehavior.m_characterPropertyIdMap == 0) ||
                (rootBehavior.m_characterPropertyIdMap->getInternal(externalId) == -1)) {
                allocateBehaviorDataAndStringData(rootBehavior);

                rootBehavior.m_data->m_stringData->m_characterPropertyNames.pushBack(
                    subBehavior.m_data->m_stringData->m_characterPropertyNames[i]);
                rootBehavior.m_data->m_characterPropertyInfos.pushBack(
                    subBehavior.m_data->m_characterPropertyInfos[i]);

                hkbSymbolIdMap* rootMap = rootBehavior.m_characterPropertyIdMap;
                if (rootMap != 0) {
                    rootMap->m_internalToExternalMap.pushBack(externalId);
                    rootMap->m_externalToInternalMap.insert(externalId,
                                                            rootMap->m_internalToExternalMap.getSize() - 1);
                }
            }
        }
    }
}
