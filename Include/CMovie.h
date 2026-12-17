#ifndef CMOVIE_H
#define CMOVIE_H

#include "CMyString.h"
#include "IPrintable.h"
#include "ISerializable.h"
class CMovie : public IPrintable, public ISerializable
{
    protected:
        CMyString m_Id;
        CMyString m_Title;
        double m_Price;
    public:
        CMovie(const CMyString &id = "", const CMyString &title = "", double price = 0);
        virtual ~CMovie();
        CMyString GetId() const;
        CMyString GetTitle() const;
        void SetTitle(const CMyString &title);
        void SetPrice(double price);
        virtual double GetPrice() const;
};
#endif
