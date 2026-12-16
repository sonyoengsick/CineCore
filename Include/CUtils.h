#ifndef UTILS_H
#define UTILS_H
#include <iostream>
#include "CMyString.h"
class CUtils
{
    public:
        static CMyString InttoStr(int n);
        static CMyString DbltoStr(double n);
        static int StrtoInt(const CMyString &str);
        static double StrtoDlb(const CMyString &str);
        static CMyString ReadLine(std::istream &is);
        static void ClearInput();
};

#endif
