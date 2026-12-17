#include "../Include/CPerson.h"
CPerson::CPerson(const CMyString &id, const CMyString &fullName, const CMyString &phone)
{
    m_Id = id;
    m_FullName = fullName;
    m_Phone = phone;
}
CPerson::~CPerson() {}
CMyString CPerson::GetID() const
{
    return m_Id;
}
CMyString CPerson::GetFullName() const
{
    return m_FullName;
}
CMyString CPerson::GetPhone() const
{
    return m_Phone;
}
