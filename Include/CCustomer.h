#ifndef CCUSTOMER_H
#define CCUSTOMER_H

#include "CPerson.h"

class CCustomer : private CPerson
{
    private:
        int m_LoyaltyPoints;
        CMyString m_Tier;
        void UpdateTier();
    public:
        CCustomer(const CMyString &id = "", const CMyString &fullName = "",
              const CMyString &phone = "", int points = 0);
        int GetLoyaltyPoints() const;
        CMyString GetTier() const;
        void AddLoyaltyPoints(int points);
        CMyString GetRole() const override;
        void PrintInfo() const override;
        CMyString ToFileString() const override;
        void FromFileString(const CMyString &line) override;
};
#endif
