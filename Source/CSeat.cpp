#include "../Include/CSeat.h"

CSeat::CSeat(bool isVIP, bool isBooked)
{
    m_IsVIP = isVIP;
    m_IsBooked = isBooked;
}

bool CSeat::IsVIP() const
{
    return m_IsVIP;
}

bool CSeat::IsBooked() const
{
    return m_IsBooked;
}

void CSeat::Book()
{
    if (m_IsBooked)
    {
        throw std::runtime_error("Ghế này đã được đặt!");
    }
    m_IsBooked = true;
}

void CSeat::Cancel()
{
    if (!m_IsBooked)
    {
        throw std::runtime_error("Ghế này chưa đặt!");
    }
    m_IsBooked = false;
}

CMyString CSeat::GetSymbol() const
{
    if (m_IsBooked)
    {
        return CMyString("[X]");
    }
    if (m_IsVIP)
    {
        return CMyString("[V]");
    }
    return CMyString("[O]");
}
