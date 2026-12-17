#ifndef CPERSON_H
#define CPERSON_H

#include "CMyString.h"
#include "IPrintable.h"
#include "ISerializable.h"

class CPerson : private IPrintable, private ISerializable
{
    protected:
        CMyString m_Id;
        CMyString m_FullName;
        CMyString m_Phone;
    public:
        CPerson(const CMyString &id = "", const CMyString &fullName = "", const CMyString &phone = "");
        virtual ~CPerson();
        CMyString GetID() const;
        CMyString GetFullName() const;
        CMyString GetPhone() const;
        virtual CMyString GetRole() const = 0;
};

#endif
