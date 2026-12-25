#ifndef CSHOWTIME_H
#define CSHOWTIME_H

#include "CMyString.h"
#include "IPrintable.h"
#include "ISerializable.h"
#include "CRoom.h"

class CShowtime : public IPrintable, public ISerializable
{
    private:
        CMyString m_Id;
        CMyString m_MovieTitle;
        CMyString m_Date;
        double m_Price;
        CRoom m_Room;
    public:
        CShowtime(const CMyString &id = "", const CMyString &movieTitle = "",
              const CMyString &date = "", double price = 0, const CRoom &room = CRoom());
        CMyString GetId() const;
        CMyString GetMovieTitle() const;
        CMyString GetDate() const;
        double GetPrice() const;
        void PrintSeatMap() const;
        void BookSeat(int r, int c);
        void CancelSeat(int r, int c);
        void PrintInfo() const override;
        CMyString ToFileString() const override;
        void FromFileString(const CMyString &line) override;
};
#endif
