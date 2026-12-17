#ifndef C3DMOVIE_H
#define C3DMOVIE_H

#include "CMovie.h"

class C3DMovie : public CMovie
{
    private:
        double m_GlassesFee;
        CMyString m_Sound;
    public:
        C3DMovie(const CMyString &id = "", const CMyString &title = "",
                 double price = 0, double glassesFee = 20000,
                 const CMyString &sound = "Dolby Atmos");
        double GetGlassesFee() const;
        CMyString GetSound() const;
        double GetPrice() const override;
        void PrintInfo() const override;
        CMyString ToFileString() const override;
        void FromFileString(const CMyString &line) override;
};

#endif
