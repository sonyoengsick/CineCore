#include "../Include/C2DMovie.h"
#include "../Include/CUtils.h"

C2DMovie::C2DMovie(const CMyString &id, const CMyString &title, double price)
    : CMovie(id, title, price)
{
}

void C2DMovie::PrintInfo() const
{
    std::cout << "[2D] " << m_Id << " | " << m_Title
              << " | Giá: " << m_Price << " VND\n";
}

CMyString C2DMovie::ToFileString() const
{
    CMyString line("MOVIE2D");
    CMyString priceStr = CUtils::DbltoStr(m_Price);
    line += "|"; line += m_Id;
    line += "|"; line += m_Title;
    line += "|"; line += priceStr;
    return line;
}

void C2DMovie::FromFileString(const CMyString &line)
{
    CMyArray<CMyString> parts = line.Trim().Split('|');
    if (parts.GetSize() < 4)
    {
        throw std::invalid_argument("Lỗi dữ liệu phim!");
    }
    m_Id = parts[1].Trim();
    m_Title = parts[2].Trim();
    m_Price = CUtils::StrtoDlb(parts[3].Trim());
    if (m_Price < 0)
    {
        m_Price = 0;
    }
}
