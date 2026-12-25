#include "../Include/CStudentTicket.h"

CStudentTicket::CStudentTicket(const CMyString &id, const CMyString &showId,
                               const CMyString &movie, const CMyString &date,
                               int r, int c, double price)
    : CTicket(id, showId, movie, date, r, c, price)
{
}

double CStudentTicket::CalculatePrice() const
{
    return m_Price * 0.8;
}

CMyString CStudentTicket::GetType() const
{
    return CMyString("STUDENT");
}
