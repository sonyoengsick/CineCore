#ifndef CMYSTRING_H
#define CMYSTRING_H

#include <iostream>
#include <stdexcept>
#include "CMyArray.h"

class CMyString
{
    private:
        char *m_pData; // con trỏ vùng nhớ động lưu chuỗi kết thúc bằng '\0'
        int m_nLength; // độ dài thực tế của chuỗi
        int StrLen(const char *str);
        int Copy(char *newStr, const char *orgStr, int cnt);
    public:
        CMyString(); // khởi tạo chuỗi
        CMyString(const char *str); // khởi tạo chuỗi từ mảng ký tự 
        CMyString(const CMyString &other); // khởi tạo bản sao sâu (Deep Copy) từ chuỗi khác
        ~CMyString(); // giải phóng vùng nhớ động m_pData
        // Nạp chồng toán tử gán & nối chuỗi
        CMyString &operator=(const CMyString &other); // gán sâu từ một đối tượng CMyString khác
        CMyString &operator=(const char *str); // gán trực tiếp từ chuỗi C (const char*)
        CMyString operator+(const CMyString &other) const; // nối hai chuỗi và trả về chuỗi mới
        CMyString &operator+=(const CMyString &other); // nối thêm chuỗi other vào cuối chuỗi hiện tại
        // Truy xuất ký tự có kiểm tra biên
        char &operator[](int idx); // truy xuất và cho phép sửa ký tự tại vị trí idx (có kiểm tra biên)
        const char &operator[](int idx) const; // chỉ đọc ký tự tại vị trí idx cho đối tượng const (có kiểm tra biên)
        // Toán tử so sánh từ điển
        bool operator==(const CMyString &other) const; // kiểm tra hai chuỗi có giống nhau hoàn toàn không
        bool operator!=(const CMyString &other) const; // kiểm tra hai chuỗi có khác nhau không
        bool operator<(const CMyString &other) const; // so sánh chuỗi hiện tại có nhỏ hơn other theo thứ tự từ điển không
        bool operator>(const CMyString &other) const; // so sánh chuỗi hiện tại có lớn hơn other theo thứ tự từ điển không
        // Nhập/xuất luồng chuẩn
        friend std::ostream &operator<<(std::ostream &os, const CMyString &str); // xuất chuỗi ra màn hình hoặc file (cout, ofstream)
        friend std::istream &operator>>(std::istream &is, CMyString &str); // nhập chuỗi từ bàn phím hoặc file (cin, ifstream)
        // Phương thức tiện ích
        int Length() const; // trả về độ dài hiện tại của chuỗi
        const char *CStr() const; // trả về con trỏ const char* để tương thích với các hàm C/file
        CMyString SubString(int start, int count) const; // trích xuất chuỗi con dài count ký tự từ vị trí start
        CMyString ToUpper() const; // trả về bản sao chuỗi đã chuyển toàn bộ sang chữ HOA
        CMyString ToLower() const; // trả về bản sao chuỗi đã chuyển toàn bộ sang chữ thường
        CMyString Trim() const; // trả về bản sao chuỗi đã cắt bỏ khoảng trắng thừa ở đầu và cuối
        int Find(const CMyString &sub) const; // tìm vị trí xuất hiện đầu tiên của chuỗi con sub 
        CMyArray<CMyString> Split(char delimiter) const; // tách chuỗi thành mảng các chuỗi con dựa theo ký tự phân cách delimiter
};

#endif
