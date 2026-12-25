#ifndef CSTUDENTTICKET_H
#define CSTUDENTTICKET_H
#include "CTicket.h"
class CStudentTicket : public CTicket
{
    public:
        CStudentTicket(const CMyString &id = "", const CMyString &showId = "",
                       const CMyString &movie = "", const CMyString &date = "",
                       int r = 0, int c = 0, double price = 0);
        double CalculatePrice() const override;
        CMyString GetType() const override;
};
#endif
