#include "../Include/CStaff.h"

CStaff::CStaff(const CMyString &id, const CMyString &fullName,
               const CMyString &phone, const CMyString &staffCode,
               const CMyString &shift)
    : CPerson(id, fullName, phone)
{
    m_StaffCode = staffCode;
    m_Shift = shift;
}

CMyString CStaff::GetRole() const
{
    return CMyString("Staff");
}

void CStaff::PrintInfo() const
{
    std::cout << "[NV] " << m_Id << " | " << m_FullName
              << " | SDT: " << m_Phone
              << " | Ma NV: " << m_StaffCode
              << " | Ca: " << m_Shift << "\n";
}

CMyString CStaff::ToFileString() const
{
    CMyString line("STAFF");
    line += "|"; line += m_Id;
    line += "|"; line += m_FullName;
    line += "|"; line += m_Phone;
    line += "|"; line += m_StaffCode;
    line += "|"; line += m_Shift;
    return line;
}

void CStaff::FromFileString(const CMyString &line)
{
    CMyArray<CMyString> parts = line.Trim().Split('|');
    if (parts.GetSize() < 6)
    {
        throw std::invalid_argument("Du lieu nhan vien khong hop le!");
    }
    m_Id = parts[1].Trim();
    m_FullName = parts[2].Trim();
    m_Phone = parts[3].Trim();
    m_StaffCode = parts[4].Trim();
    m_Shift = parts[5].Trim();
}
