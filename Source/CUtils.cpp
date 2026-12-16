#include "../Include/CUtils.h"
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <utility>

CMyString CUtils::InttoStr(int n)
{
    char tmp[32];
    if (n == 0) return CMyString("0");
    int len = 0;
    bool isNev = false;
    long long num = static_cast<long long> (n);
    if (n < 0) isNev = true;
    if (isNev) num += num * (-2);
    while (num > 0)
    {
        tmp[++len] = static_cast<char> ('0' + (num % 10));
        num /= 10;
    }
    if (isNev) tmp[++len] = '-';
    for (int i = 0; i < len / 2; ++i)
        std::swap(tmp[i], tmp[len - i - 1]);
    tmp[len] = '\0';
    return CMyString(tmp);
}
CMyString CUtils::DbltoStr(double n)
{
    int num;
    if (n >= 0) n += 0.5; else n -= 0.5;
    num = static_cast <int> (n);
    return InttoStr(num);
}
int CUtils::StrtoInt(const CMyString &str)
{
    return std::atoi(str.CStr());
}
double CUtils::StrtoDlb(const CMyString &str)
{
    return std::atof(str.CStr());
}
CMyString CUtils::ReadLine(std::istream &is)
{
    char tmp[256];
    is.getline(tmp, 256);
    return CMyString(tmp).Trim();
}
void CUtils::ClearInput()
{
    std::cin.clear();
    std::cin.ignore(1000, '\n');
}