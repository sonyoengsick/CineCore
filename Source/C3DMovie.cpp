#include "../Include/C3DMovie.h"
#include "../Include/CUtils.h"

C3DMovie::C3DMovie(const CMyString &id, const CMyString &title,
                   double price, double glassesFee, const CMyString &sound)
    : CMovie(id, title, price)
{
    if (glassesFee < 0)
        m_GlassesFee = 0;
    else
        m_GlassesFee = glassesFee;
    m_Sound = sound;
}

double C3DMovie::GetGlassesFee() const
{
    return m_GlassesFee;
}

CMyString C3DMovie::GetSound() const
{
    return m_Sound;
}

double C3DMovie::GetPrice() const
{
    return m_Price + m_GlassesFee;
}

void C3DMovie::PrintInfo() const
{
    std::cout << "[3D] " << m_Id << " | " << m_Title
              << " | Giá: " << GetPrice() << " VND"
              << " (Kính: +" << m_GlassesFee
              << ", Âm thanh: " << m_Sound << ")\n";
}

CMyString C3DMovie::ToFileString() const
{
    CMyString line("MOVIE3D");
    CMyString priceStr = CUtils::DbltoStr(m_Price);
    CMyString feeStr = CUtils::DbltoStr(m_GlassesFee);
    line += "|"; line += m_Id;
    line += "|"; line += m_Title;
    line += "|"; line += priceStr;
    line += "|"; line += feeStr;
    line += "|"; line += m_Sound;
    return line;
}

void C3DMovie::FromFileString(const CMyString &line)
{
    CMyArray<CMyString> parts = line.Trim().Split('|');
    if (parts.GetSize() < 6)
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
    m_GlassesFee = CUtils::StrtoDlb(parts[4].Trim());
    if (m_GlassesFee < 0)
    {
        m_GlassesFee = 0;
    }
    m_Sound = parts[5].Trim();
}
