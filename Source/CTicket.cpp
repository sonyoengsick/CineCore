#include "../Include/CTicket.h"
#include "../Include/CUtils.h"

CTicket::CTicket(const CMyString &id, const CMyString &showId,
                 const CMyString &movie, const CMyString &date,
                 int r, int c, double price)
{
    m_Id = id;
    m_ShowtimeId = showId;
    m_MovieTitle = movie;
    m_Date = date;
    m_Row = (r < 0) ? 0 : r;
    m_Col = (c < 0) ? 0 : c;
    m_Price = (price < 0) ? 0 : price;
}

CTicket::~CTicket()
{
}

CMyString CTicket::GetId() const
{
    return m_Id;
}

CMyString CTicket::GetShowtimeId() const
{
    return m_ShowtimeId;
}

CMyString CTicket::GetMovieTitle() const
{
    return m_MovieTitle;
}

CMyString CTicket::GetDate() const
{
    return m_Date;
}

int CTicket::GetRow() const
{
    return m_Row;
}

int CTicket::GetCol() const
{
    return m_Col;
}

void CTicket::PrintInfo() const
{
    std::cout << "[VE " << GetType() << "] " << m_Id
              << " | Suat: " << m_ShowtimeId
              << " | Phim: " << m_MovieTitle
              << " | Ngay: " << m_Date
              << " | Ghe: (" << (m_Row + 1) << ", " << (m_Col + 1) << ")"
              << " | Thanh tien: " << CalculatePrice() << " VND\n";
}

CMyString CTicket::ToFileString() const
{
    CMyString line("TICKET");
    line += "|"; line += GetType();
    line += "|"; line += m_Id;
    line += "|"; line += m_ShowtimeId;
    line += "|"; line += m_MovieTitle;
    line += "|"; line += m_Date;
    line += "|"; line += CUtils::InttoStr(m_Row);
    line += "|"; line += CUtils::InttoStr(m_Col);
    line += "|"; line += CUtils::DbltoStr(m_Price);
    return line;
}

void CTicket::FromFileString(const CMyString &line)
{
    CMyArray<CMyString> parts = line.Trim().Split('|');
    if (parts.GetSize() < 9)
    {
        throw std::invalid_argument("Du lieu ve khong hop le!");
    }
    m_Id = parts[2].Trim();
    m_ShowtimeId = parts[3].Trim();
    m_MovieTitle = parts[4].Trim();
    m_Date = parts[5].Trim();
    m_Row = CUtils::StrtoInt(parts[6].Trim());
    m_Col = CUtils::StrtoInt(parts[7].Trim());
    m_Price = CUtils::StrtoDlb(parts[8].Trim());
    if (m_Price < 0)
    {
        m_Price = 0;
    }
}
