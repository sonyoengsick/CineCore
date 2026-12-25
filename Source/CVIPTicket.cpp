#include "../Include/CVIPTicket.h"
#include "../Include/CUtils.h"

CVIPTicket::CVIPTicket(const CMyString &id, const CMyString &showId,
                       const CMyString &movie, const CMyString &date,
                       int r, int c, double price, double surcharge)
    : CTicket(id, showId, movie, date, r, c, price)
{
    if (surcharge < 0)
        m_VIPSurcharge = 0;
    else
        m_VIPSurcharge = surcharge;
}

double CVIPTicket::GetSurcharge() const
{
    return m_VIPSurcharge;
}

double CVIPTicket::CalculatePrice() const
{
    return m_Price + m_VIPSurcharge;
}

CMyString CVIPTicket::GetType() const
{
    return CMyString("VIP");
}

CMyString CVIPTicket::ToFileString() const
{
    CMyString line = CTicket::ToFileString();
    line += "|"; line += CUtils::DbltoStr(m_VIPSurcharge);
    return line;
}

void CVIPTicket::FromFileString(const CMyString &line)
{
    CTicket::FromFileString(line);
    CMyArray<CMyString> parts = line.Trim().Split('|');
    if (parts.GetSize() >= 10)
    {
        m_VIPSurcharge = CUtils::StrtoDlb(parts[9].Trim());
        if (m_VIPSurcharge < 0)
        {
            m_VIPSurcharge = 0;
        }
    }
    else
    {
        m_VIPSurcharge = 30000;
    }
}
