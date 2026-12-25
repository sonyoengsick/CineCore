#ifndef CTICKET_H
#define CTICKET_H
#include "CMyString.h"
#include "IPrintable.h"
#include "ISerializable.h"
class CTicket : public IPrintable, public ISerializable
{
    protected:
        CMyString m_Id;
        CMyString m_ShowtimeId;
        CMyString m_MovieTitle;
        CMyString m_Date;
        int m_Row;
        int m_Col;
        double m_Price;
    public:
        CTicket(const CMyString &id = "", const CMyString &showId = "",
                const CMyString &movie = "", const CMyString &date = "",
                int r = 0, int c = 0, double price = 0);
        virtual ~CTicket();
        CMyString GetId() const;
        CMyString GetShowtimeId() const;
        CMyString GetMovieTitle() const;
        CMyString GetDate() const;
        int GetRow() const;
        int GetCol() const;
        virtual double CalculatePrice() const = 0;
        virtual CMyString GetType() const = 0;
        void PrintInfo() const override;
        CMyString ToFileString() const override;
        void FromFileString(const CMyString &line) override;
};
#endif
