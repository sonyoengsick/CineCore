#ifndef CSEAT_H
#define CSEAT_H

#include "CMyString.h"
class CSeat
{
    private:
        bool m_IsVIP;
        bool m_IsBooked;
    public:
        CSeat(bool isVIP = false, bool isBooked = false);
        bool IsVIP() const;
        bool IsBooked() const;
        void Book();
        void Cancel();
        CMyString GetSymbol() const;
};
#endif
