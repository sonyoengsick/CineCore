#ifndef C2DMOVIE_H
#define C2DMOVIE_H

#include "CMovie.h"

class C2DMovie : public CMovie
{
    public:
        C2DMovie(const CMyString &id = "", const CMyString &title = "", double price = 0);
        void PrintInfo() const override;
        CMyString ToFileString() const override;
        void FromFileString(const CMyString &line) override;
};

#endif
