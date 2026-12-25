#include "../Include/CStandardTicket.h"

CStandardTicket::CStandardTicket(const CMyString &id, const CMyString &showId,
                                 const CMyString &movie, const CMyString &date,
                                 int r, int c, double price)
    : CTicket(id, showId, movie, date, r, c, price)
{
}

double CStandardTicket::CalculatePrice() const
{
    return m_Price;
}

CMyString CStandardTicket::GetType() const
{
    return CMyString("STANDARD");
}
