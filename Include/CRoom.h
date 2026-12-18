#ifndef CROOM_H
#define CROOM_H

#include "CMyString.h"
#include "CMyMatrix.h"
#include "CSeat.h"
class CRoom
{
    private:
        CMyString m_Id;
        int m_Rows;
        int m_Cols;
        CMyMatrix<CSeat> m_SeatGrid;

    public:
        CRoom(const CMyString &id = "R01", int rows = 10, int cols = 12);
        CMyString GetId() const;
        int GetRows() const;
        int GetCols() const;
        void BookSeat(int r, int c);
        void CancelSeat(int r, int c);
        void PrintSeatMap() const;
        CMyString GetBookedStr() const;
        void LoadBookedStr(const CMyString &s);
};
#endif
