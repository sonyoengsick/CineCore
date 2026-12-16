#ifndef IPRINTABLE_H
#define IPRINTABLE_H
class IPrintable
{
    public:
        virtual ~IPrintable() {}
        virtual void PrintInfo() const = 0;
};
#endif