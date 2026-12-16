#ifndef ISERIALIZABLE_H
#define ISERIALIZABLE_H
#include "CMyString.h"
class ISerializable
{
    public:
        virtual ~ISerializable() {}
        virtual CMyString ToFileString() const = 0;
        virtual void FromFileString(const CMyString &line) = 0;
};
#endif