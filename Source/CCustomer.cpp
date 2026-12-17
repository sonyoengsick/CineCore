#include "../Include/CCustomer.h"
#include "../Include/CUtils.h"
void CCustomer::UpdateTier()
{
    if (m_LoyaltyPoints >= 1000)
        m_Tier = CMyString("DIAMOND");
    else if (m_LoyaltyPoints >= 500)
        m_Tier = CMyString("GOLD");
    else if (m_LoyaltyPoints >= 200)
        m_Tier = CMyString("SILVER");
    else m_Tier = CMyString("STANDARD");
        
}
CCustomer::CCustomer(const CMyString &id, const CMyString &fullName,
              const CMyString &phone, int points)
    : CPerson(id, fullName, phone)
{
    if (points < 0) m_LoyaltyPoints = 0;
    else m_LoyaltyPoints = points;
    UpdateTier();
}
int CCustomer::GetLoyaltyPoints()const
{
    return m_LoyaltyPoints;
}
CMyString CCustomer::GetTier() const
{
    return m_Tier;
}
CMyString CCustomer::GetRole() const 
{
    return CMyString("Customer");
}
void CCustomer::AddLoyaltyPoints(int points)
{
    if (points < 0)
        throw std::invalid_argument("Điểm không hợp lệ!");
    m_LoyaltyPoints += points;
    UpdateTier();
}
void CCustomer::PrintInfo() const
{
    std::cout << "[KH] " << m_Id << " | " << m_FullName
              << " | SDT: " << m_Phone
              << " | Diem: " << m_LoyaltyPoints
              << " | Hang: " << m_Tier << "\n";
}
CMyString CCustomer::ToFileString() const
{
    CMyString line("CUSTOMER");
    CMyString Points = CUtils::InttoStr(m_LoyaltyPoints);
    line += "|"; line += m_Id;
    line += "|"; line += m_FullName;
    line += "|"; line += m_Phone;
    line += "|"; line += Points;
    return line;
}

void CCustomer::FromFileString(const CMyString &line)
{
    CMyArray<CMyString> parts = line.Trim().Split('|');
    if (parts.GetSize() < 5)
    {
        throw std::invalid_argument("Du lieu khach hang khong hop le!");
    }
    m_Id = parts[1].Trim();
    m_FullName = parts[2].Trim();
    m_Phone = parts[3].Trim();
    m_LoyaltyPoints = CUtils::StrtoInt(parts[4].Trim());
    if (m_LoyaltyPoints < 0)
    {
        m_LoyaltyPoints = 0;
    }
    UpdateTier();
}
