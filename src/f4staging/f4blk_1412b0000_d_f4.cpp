// src/f4staging/f4blk_1412b0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x1412bd280
namespace f4m_1412bd280 {
namespace Scaleform {
namespace GFx {

class Value
{
public:
    enum ValueType {
        VT_Undefined = 0, VT_String = 6, VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40, VTC_TypeMask = 0x8f
    };
    class ObjectInterface
    {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

private:
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    union ValueUnion {
        const char* pString;
        void* pData;
    };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

}
}

class BGSSaveLoadFileEntry
{
public:
    const char* GetPlayTime();
};

int BSsprintf(char* buffer, unsigned __int64 size, const char* format, ...);

extern SettingT<GameSettingCollection> sMenuDispalyDayAbbreviation;
extern SettingT<GameSettingCollection> sMenuDispalyHourAbbreviation;
extern SettingT<GameSettingCollection> sMenuDispalyMinuteAbbreviation;
extern SettingT<GameSettingCollection> sMenuDispalyDays;
extern SettingT<GameSettingCollection> sMenuDispalyHours;
extern SettingT<GameSettingCollection> sMenuDispalyMinutes;

inline const char* GetStr(Setting& s) { return s.uValue.str; }
inline unsigned __int64 Parse(const char* s, char** e, int b) { return _strtoui64(s, e, b); }
namespace
{

// src: PC_PDB_2019 0x1412bd280
void SetPlayTime(Scaleform::GFx::Value& arPanelObj, BGSSaveLoadFileEntry* apEntry)
{
    const char* pPlayTime = apEntry->GetPlayTime();
    if (pPlayTime == 0 || *pPlayTime == 0)
    {
        Scaleform::GFx::Value playTime("");
        arPanelObj.SetMember("playTime", playTime);
    }
    else if (strchr(pPlayTime, '.'))
    {
        Scaleform::GFx::Value playTime(pPlayTime);
        arPanelObj.SetMember("playTime", playTime);
    }
    else if (strlen(pPlayTime) == 6)
    {
        char day[10] = {};
        char min[10] = {};
        char sec[10] = {};
        strncpy_s(day, 3, pPlayTime, 2);
        strncpy_s(min, 3, pPlayTime + 2, 2);
        strncpy_s(sec, 3, pPlayTime + 4, 2);
        char* end;
        char buffer[260];
        BSsprintf(buffer, sizeof(buffer), "%u%s.%u%s.%u%s.%u%s.%u%s.%u%s",
                  (unsigned int)Parse(day, &end, 10), GetStr(sMenuDispalyDayAbbreviation),
                  (unsigned int)Parse(min, &end, 10), GetStr(sMenuDispalyHourAbbreviation),
                  (unsigned int)Parse(sec, &end, 10), GetStr(sMenuDispalyMinuteAbbreviation),
                  (unsigned int)Parse(day, &end, 10), GetStr(sMenuDispalyDays),
                  (unsigned int)Parse(min, &end, 10), GetStr(sMenuDispalyHours),
                  (unsigned int)Parse(sec, &end, 10), GetStr(sMenuDispalyMinutes));
        Scaleform::GFx::Value playTime(buffer);
        arPanelObj.SetMember("playTime", playTime);
    }
    else
    {
        Scaleform::GFx::Value playTime("-d -h -m");
        arPanelObj.SetMember("playTime", playTime);
    }
}

}
}   // namespace f4m_1412bd280

// @f4 0x1412bd5a0
namespace f4m_1412bd5a0 {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            class ObjectInterface;
            enum ValueType
            {
                VT_Number = 5,
                VT_String = 6,
                VT_DisplayObject = 10,
                VTC_ManagedBit = 0x40
            };

            union ValueUnion
            {
                double NValue;
                const char* pString;
                void* pData;
            };

            class ObjectInterface
            {
            public:
                bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
                bool PushBack(void* pdata, const Value& value);
                void ObjectRelease(Value* pval, void* pdata);
            };

            ObjectInterface* pObjectInterface;
            ValueType Type;
            ValueUnion mValue;

            
            Value() : pObjectInterface(0), Type((ValueType)0) {}
            Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
            Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
            void SetString(const char* ps) { pObjectInterface = 0; Type = VT_String; mValue.pString = ps; }
            void SetNumber(double v) { pObjectInterface = 0; Type = VT_Number; mValue.NValue = v; }


            ~Value()
            {
                if (IsManagedValue())
                    ObjectRelease();
            }

            bool IsManagedValue() const { return ((Type & VTC_ManagedBit) != 0); }
            bool IsDisplayObject() const { return (Type & 0x8f) == VT_DisplayObject; }
            void ObjectRelease() { pObjectInterface->ObjectRelease(this, mValue.pData); }

            bool SetMember(const char* name, const Value& val)
            {
                return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
            }

            bool PushBack(const Value& val)
            {
                return pObjectInterface->PushBack(mValue.pData, val);
            }
        };
    }
}

using Scaleform::GFx::Value;

extern const char DAT_142d124d8[];
extern const char DAT_142d1a378[];

struct CharacterID
{
    double id;
};

void FUN_1420ff480(void* pMovie, Value* pValue, const char* pClassName, const Value* pArgs, unsigned int numArgs);

struct SaveLoadLambda
{
    void* pMovie;
    Value* pObject;
    double* pID;
    Value* pArray;

    // src: PC_PDB_2019 0x1412bd5a0
    int FUN_1412bd5a0(CharacterID aID, const BSFixedString& arName) const;
};

int SaveLoadLambda::FUN_1412bd5a0(CharacterID aID, const BSFixedString& arName) const
{
    if (arName.QLength())
    {
        
        FUN_1420ff480(pMovie, pObject, 0, 0, 0);
        pObject->SetMember(DAT_142d1a378, Value(arName.QString()));
        double id = aID.id;
        *pID = id;
        pObject->SetMember(DAT_142d124d8, Value(id));
        pArray->PushBack(*pObject);

    }
    return 1;
}
}   // namespace f4m_1412bd5a0
