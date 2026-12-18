#include "../Include/CMyString.h"
int CMyString::StrLen(const char *str)// Tính độ dài chuỗi C 
    {
        if (str == nullptr) return 0;
        int idx = 0;
        while (str[idx] != '\0') ++idx;
        return idx;
    }
int CMyString::Copy(char *newStr, const char *orgStr, int cnt)// Sao chép đúng cnt kí tự
    {
        for (int i = 0; i < cnt; ++i)
        {
            newStr[i] = orgStr[i];
        }
        newStr[cnt] = '\0';
        return cnt;
    }

// Kiểm tra ký tự c có phải khoảng trắng (space, tab, xuống dòng...) không
bool isSpaceChar(char c)
    {
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f')
            return true;
        return false;
    }
// So sánh hai chuỗi theo thứ tự từ điển: trả về -1 (a < b), 0 (a == b), 1 (a > b)
int CompareStrings(const char *a, const char *b)
    {
        int i = 0;
        while (a[i] != '\0' && b[i] != '\0')
        {
            unsigned char A = static_cast<unsigned char>(a[i]);
            unsigned char B = static_cast<unsigned char>(b[i]);
            if (A != B) 
                if (A < B) return -1; else return 1;
            ++i;
        }
        if (a[i] == b[i]) return 0;
        if (a[i] == '\0') return -1; else return 1;
    }
CMyString::CMyString()
{
    m_nLength = 0;
    m_pData = new char[1];
    m_pData[0] = '\0';
}

// Constructor từ const char*: cấp phát vùng nhớ và sao chép nội dung chuỗi C
CMyString::CMyString(const char *str)
{
    m_nLength = StrLen(str);
    m_pData = new char[m_nLength + 1];
    if (str != nullptr)
    {
        Copy(m_pData, str, m_nLength);
    }
    else
    {
        m_pData[0] = '\0';
    }
}

// Copy Constructor: sao chép sâu (Deep Copy) dữ liệu từ đối tượng other
CMyString::CMyString(const CMyString &other)
{
    m_nLength = other.m_nLength;
    m_pData = new char[m_nLength + 1];
    Copy(m_pData, other.m_pData, m_nLength);
}

// Destructor: giải phóng vùng nhớ động của chuỗi
CMyString::~CMyString()
{
    delete[] m_pData;
}

// Nạp chồng toán tử gán & nối chuỗi

// Toán tử gán sâu từ một CMyString khác (có kiểm tra tự gán)
CMyString &CMyString::operator=(const CMyString &other)
{
    if (this == &other) return *this;
    char *newData = new char[other.m_nLength + 1];
    Copy(newData, other.m_pData, other.m_nLength);
    delete[] m_pData;
    m_pData = newData;
    m_nLength = other.m_nLength;
    return *this;
}

// Toán tử gán trực tiếp từ chuỗi C (const char*)
CMyString &CMyString::operator=(const char *str)
{
    int newLen = StrLen(str);
    char *newData = new char[newLen + 1];
    if (str != nullptr)
    {
        Copy(newData, str, newLen);
    }
    else
    {
        newData[0] = '\0';
    }
    delete[] m_pData;
    m_pData = newData;
    m_nLength = newLen;
    return *this;
}

// Toán tử +: nối chuỗi hiện tại với other và trả về chuỗi mới
CMyString CMyString::operator+(const CMyString &other) const
{
    CMyString res;
    delete[] res.m_pData;
    res.m_nLength = m_nLength + other.m_nLength;
    res.m_pData = new char[res.m_nLength + 1];
    for (int i = 0; i < m_nLength; ++i)
    {
        res.m_pData[i] = m_pData[i];
    }
    for (int j = 0; j < other.m_nLength; ++j)
    {
        res.m_pData[m_nLength + j] = other.m_pData[j];
    }
    res.m_pData[res.m_nLength] = '\0';
    return res;
}

// Toán tử +=: nối thêm nội dung của other vào cuối chuỗi hiện tại
CMyString &CMyString::operator+=(const CMyString &other)
{
    int newLen = m_nLength + other.m_nLength;
    char *newData = new char[newLen + 1];
    for (int i = 0; i < m_nLength; ++i)
    {
        newData[i] = m_pData[i];
    }
    for (int j = 0; j < other.m_nLength; ++j)
    {
        newData[m_nLength + j] = other.m_pData[j];
    }
    newData[newLen] = '\0';
    delete[] m_pData;
    m_pData = newData;
    m_nLength = newLen;
    return *this;
}

// Truy xuất ký tự có kiểm tra biên

// Toán tử [] (không const): trả về tham chiếu ký tự tại idx để đọc hoặc sửa
char &CMyString::operator[](int idx)
{
    if (idx < 0 || idx >= m_nLength)
    {
        throw std::out_of_range("Index vuot bien");
    }
    return m_pData[idx];
}

// Toán tử [] (const): chỉ đọc ký tự tại idx cho đối tượng hằng
const char &CMyString::operator[](int idx) const
{
    if (idx < 0 || idx >= m_nLength)
    {
        throw std::out_of_range("Index vuot bien");
    }
    return m_pData[idx];
}

// Toán tử so sánh từ điển

// Kiểm tra hai chuỗi có bằng nhau hoàn toàn không
bool CMyString::operator==(const CMyString &other) const
{
    if (m_nLength != other.m_nLength) return false;
    return CompareStrings(m_pData, other.m_pData) == 0;
}

// Kiểm tra hai chuỗi có khác nhau không
bool CMyString::operator!=(const CMyString &other) const
{
    return !(*this == other);
}

// Kiểm tra chuỗi hiện tại có nhỏ hơn other theo thứ tự từ điển không
bool CMyString::operator<(const CMyString &other) const
{
    return CompareStrings(m_pData, other.m_pData) < 0;
}

// Kiểm tra chuỗi hiện tại có lớn hơn other theo thứ tự từ điển không
bool CMyString::operator>(const CMyString &other) const
{
    return CompareStrings(m_pData, other.m_pData) > 0;
}

// Nhập/xuất luồng chuẩn

// Toán tử <<: ghi nội dung chuỗi ra luồng xuất (cout, ofstream...)
std::ostream &operator<<(std::ostream &os, const CMyString &str)
{
    os << str.m_pData;
    return os;
}

// Toán tử >>: đọc một từ từ luồng nhập (cin, ifstream...), tự mở rộng bộ đệm động
std::istream &operator>>(std::istream &is, CMyString &str)
{
    char ch = '\0';
    while (is.get(ch) && isSpaceChar(ch))
    {
        continue;
    }
    if (!is)
    {
        return is;
    }

    int cap = 16;
    int len = 0;
    char *buf = new char[cap];
    buf[len++] = ch;

    while (is.get(ch) && !isSpaceChar(ch))
    {
        if (len + 1 >= cap)
        {
            cap *= 2;
            char *newBuf = new char[cap];
            for (int i = 0; i < len; ++i)
            {
                newBuf[i] = buf[i];
            }
            delete[] buf;
            buf = newBuf;
        }
        buf[len++] = ch;
    }
    buf[len] = '\0';
    delete[] str.m_pData;
    str.m_pData = buf;
    str.m_nLength = len;
    return is;
}

// Phương thức tiện ích

// Trả về độ dài hiện tại của chuỗi
int CMyString::Length() const
{
    return m_nLength;
}

// Trả về con trỏ const char* để dùng với các hàm C hoặc mở file
const char *CMyString::CStr() const
{
    return m_pData;
}

// Trích xuất chuỗi con độ dài tối đa count ký tự bắt đầu từ vị trí start
CMyString CMyString::SubString(int start, int count) const
{
    if (start < 0 || start > m_nLength || count < 0)
    {
        throw std::out_of_range("Khong hop le!");
    }
    int cntCut;
    if (start + count > m_nLength) cntCut = m_nLength - start; else cntCut = count;
    CMyString res;
    delete[] res.m_pData;
    res.m_nLength = cntCut;
    res.m_pData = new char[cntCut + 1];
    res.Copy(res.m_pData, m_pData + start, cntCut);
    return res;
}

// Trả về bản sao chuỗi đã chuyển toàn bộ chữ cái thường thành chữ HOA
CMyString CMyString::ToUpper() const
{
    CMyString res(*this);
    for (int i = 0; i < res.m_nLength; ++i)
    {
        if (res.m_pData[i] >= 'a' && res.m_pData[i] <= 'z')
        {
            res.m_pData[i] = static_cast<char>(res.m_pData[i] - 'a' + 'A');
        }
    }
    return res;
}

// Trả về bản sao chuỗi đã chuyển toàn bộ chữ cái HOA thành chữ thường
CMyString CMyString::ToLower() const
{
    CMyString res(*this);
    for (int i = 0; i < res.m_nLength; ++i)
    {
        if (res.m_pData[i] >= 'A' && res.m_pData[i] <= 'Z')
        {
            res.m_pData[i] = static_cast<char>(res.m_pData[i] - 'A' + 'a');
        }
    }
    return res;
}

// Trả về bản sao chuỗi đã cắt bỏ khoảng trắng thừa ở đầu và cuối
CMyString CMyString::Trim() const
{
    int l = 0;
    while (l < m_nLength && isSpaceChar(m_pData[l]))
    {
        ++l;
    }
    int r = m_nLength - 1;
    while (r >= l && isSpaceChar(m_pData[r]))
    {
        --r;
    }
    if (l > r)
    {
        return CMyString();
    }
    return SubString(l, r - l + 1);
}

// Tìm vị trí xuất hiện đầu tiên của chuỗi con sub (trả về -1 nếu không tìm thấy)
int CMyString::Find(const CMyString &sub) const
{
    if (sub.m_nLength == 0) return 0;
    if (sub.m_nLength > m_nLength) return -1;
    for (int i = 0; i <= m_nLength - sub.m_nLength; ++i)
    {
        int j = 0;
        while (j < sub.m_nLength && m_pData[i + j] == sub.m_pData[j])
        {
            ++j;
        }
        if (j == sub.m_nLength) return i;
    }
    return -1;
}

// Tách chuỗi hiện tại thành mảng CMyArray<CMyString> dựa theo ký tự phân cách delimiter
CMyArray <CMyString> CMyString::Split(char delimiter) const
{
    CMyArray <CMyString> parts;
    if (m_nLength == 0) return parts;

    int start = 0;
    for (int i = 0; i <= m_nLength; ++i)
    {
        if (i == m_nLength || m_pData[i] == delimiter)
        {
            parts.PushBack(SubString(start, i - start));
            start = i + 1;
        }
    }
    return parts;
}
