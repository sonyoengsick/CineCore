#include "../Include/CMovie.h"

CMovie::CMovie(const CMyString &id, const CMyString &title, double price)
{
    m_Id = id;
    m_Title = title;
    if (price < 0)
        m_Price = 0;
    else
        m_Price = price;
}

CMovie::~CMovie() {}
CMyString CMovie::GetId() const
{
    return m_Id;
}

CMyString CMovie::GetTitle() const
{
    return m_Title;
}

void CMovie::SetTitle(const CMyString &title)
{
    if (title.Trim().Length() == 0)
        throw std::invalid_argument("Lỗi tên phim!");
    m_Title = title.Trim();
}

void CMovie::SetPrice(double price)
{
    if (price < 0)
        throw std::invalid_argument("Lỗi giá vé!");
    m_Price = price;
}

double CMovie::GetPrice() const
{
    return m_Price;
}
