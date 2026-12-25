#ifndef CVIPTICKET_H
#define CVIPTICKET_H
#include "CTicket.h"
class CVIPTicket : public CTicket
{
    private:
        double m_VIPSurcharge;
    public:
        CVIPTicket(const CMyString &id = "", const CMyString &showId = "",
                   const CMyString &movie = "", const CMyString &date = "",
                   int r = 0, int c = 0, double price = 0, double surcharge = 30000);
        double GetSurcharge() const;
        double CalculatePrice() const override;
        CMyString GetType() const override;
        CMyString ToFileString() const override;
        void FromFileString(const CMyString &line) override;
};
#endif
