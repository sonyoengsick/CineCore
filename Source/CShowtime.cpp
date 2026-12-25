#include "../Include/CShowtime.h"
#include "../Include/CUtils.h"

CShowtime::CShowtime(const CMyString &id, const CMyString &movieTitle,
                     const CMyString &date, double price, const CRoom &room)
    : m_Room(room)
{
    m_Id = id;
    m_MovieTitle = movieTitle;
    m_Date = date;
    if (price < 0)
        m_Price = 0;
    else
        m_Price = price;
}

CMyString CShowtime::GetId() const
{
    return m_Id;
}

CMyString CShowtime::GetMovieTitle() const
{
    return m_MovieTitle;
}

CMyString CShowtime::GetDate() const
{
    return m_Date;
}

double CShowtime::GetPrice() const
{
    return m_Price;
}

void CShowtime::PrintSeatMap() const
{
    m_Room.PrintSeatMap();
}

void CShowtime::BookSeat(int r, int c)
{
    m_Room.BookSeat(r, c);
}

void CShowtime::CancelSeat(int r, int c)
{
    m_Room.CancelSeat(r, c);
}

void CShowtime::PrintInfo() const
{
    std::cout << "[SUAT CHIEU] " << m_Id << " | Phim: " << m_MovieTitle
              << " | Ngay: " << m_Date
              << " | Phong: " << m_Room.GetId()
              << " | Gia: " << m_Price << " VND\n";
}

CMyString CShowtime::ToFileString() const
{
    CMyString line("SHOWTIME");
    line += "|"; line += m_Id;
    line += "|"; line += m_MovieTitle;
    line += "|"; line += m_Date;
    line += "|"; line += CUtils::DbltoStr(m_Price);
    line += "|"; line += m_Room.GetId();
    line += "|"; line += CUtils::InttoStr(m_Room.GetRows());
    line += "|"; line += CUtils::InttoStr(m_Room.GetCols());
    line += "|"; line += m_Room.GetBookedStr();
    return line;
}

void CShowtime::FromFileString(const CMyString &line)
{
    CMyArray<CMyString> parts = line.Trim().Split('|');
    if (parts.GetSize() < 9)
    {
        throw std::invalid_argument("Du lieu suat chieu khong hop le!");
    }
    m_Id = parts[1].Trim();
    m_MovieTitle = parts[2].Trim();
    m_Date = parts[3].Trim();
    m_Price = CUtils::StrtoDlb(parts[4].Trim());
    if (m_Price < 0)
    {
        m_Price = 0;
    }
    CMyString roomId = parts[5].Trim();
    int rows = CUtils::StrtoInt(parts[6].Trim());
    int cols = CUtils::StrtoInt(parts[7].Trim());
    m_Room = CRoom(roomId, rows, cols);
    m_Room.LoadBookedStr(parts[8].Trim());
}
