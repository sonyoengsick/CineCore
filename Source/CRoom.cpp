#include "../Include/CRoom.h"
#include "../Include/CUtils.h"

CRoom::CRoom(const CMyString &id, int rows, int cols)
{
    m_Id = id;
    m_Rows = rows;
    m_Cols = cols;
    m_SeatGrid.Resize(rows, cols);
    for (int i = 0; i < m_Rows; ++i)
    {
        bool vip = (i >= 4 && i <= 8);
        for (int j = 0; j < m_Cols; ++j)
        {
            m_SeatGrid(i, j) = CSeat(vip, false);
        }
    }
}

CMyString CRoom::GetId() const
{
    return m_Id;
}

int CRoom::GetCols() const
{
    return m_Cols;
}

int CRoom::GetRows() const
{
    return m_Rows;
}

void CRoom::BookSeat(int r, int c)
{
    m_SeatGrid(r, c).Book();
}

void CRoom::CancelSeat(int r, int c)
{
    m_SeatGrid(r, c).Cancel();
}

void CRoom::PrintSeatMap() const
{
    std::cout << "--- SO DO CHO NGOI PHONG " << m_Id
              << " ([O] Trong | [V] VIP | [X] Da dat) ---\n";
    // In tieu de cot (1..m_Cols), can le bang khoang trang khong dung <iomanip>
    std::cout << "     ";
    for (int j = 1; j <= m_Cols; ++j)
    {
        std::cout << "|" << j << "| ";
    }
    std::cout << "\n";
    // In tung hang (1..m_Rows)
    for (int i = 1; i <= m_Rows; ++i)
    {
        if (i < 10)
            std::cout << "|" << i << "|  ";
        else
            std::cout << "|" << i << "| ";

        for (int j = 1; j <= m_Cols; ++j)
        {
            std::cout << m_SeatGrid(i - 1, j - 1).GetSymbol();
            if (j < 10)
                std::cout << " ";
            else
                std::cout << "  ";
        }
        std::cout << "\n";
    }
}
CMyString CRoom::GetBookedStr() const
{
    CMyString res("");
    for (int i = 0; i < m_Rows; ++i)
    {
        for (int j = 0; j < m_Cols; ++j)
        {
            if (m_SeatGrid(i, j).IsBooked())
            {
                if (res.Length() > 0)
                    res += CMyString(",");
                res += CUtils::InttoStr(i) + CMyString("-") + CUtils::InttoStr(j);
            }
        }
    }
    if  (res.Length() == 0) return CMyString("NONE"); else return res;
}

void CRoom::LoadBookedStr(const CMyString &s)
{
    CMyString clean = s.Trim();
    if (clean.Length() == 0 || clean == CMyString("NONE"))
    {
        return;
    }
    CMyArray <CMyString> tokens = clean.Split(',');
    for (int i = 0; i < tokens.GetSize(); ++i)
    {
        CMyArray <CMyString> coords = tokens[i].Trim().Split('-');
        if (coords.GetSize() == 2)
        {
            int r = CUtils::StrtoInt(coords[0].Trim());
            int c = CUtils::StrtoInt(coords[1].Trim());
            if (r >= 0 && r < m_Rows && c >= 0 && c < m_Cols && !m_SeatGrid(r, c).IsBooked())
            {
                m_SeatGrid(r, c).Book();
            }
        }
    }
}
