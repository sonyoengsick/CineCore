#ifndef CSTAFF_H
#define CSTAFF_H

#include "CPerson.h"
class CStaff : public CPerson
{
    private:
        CMyString m_StaffCode;
        CMyString m_Shift;
    public:
        CStaff(const CMyString &id = "", const CMyString &fullName = "",
            const CMyString &phone = "", const CMyString &staffCode = "",
            const CMyString &shift = "Ca Sang");
        CMyString GetRole() const override;
        void PrintInfo() const override;
        CMyString ToFileString() const override;
        void FromFileString(const CMyString &line) override;
    };

#endif
