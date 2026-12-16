#ifndef CMYMATRIX_H
#define CMYMATRIX_H

#include <stdexcept>

template <typename T>
class CMyMatrix
{
    private:
        T **m_pGrid; // mảng con trỏ 2 chiều 
        int m_nRows; // số hàng 
        int m_nCols; // số cột
        void Allocate(int rows, int cols); // cấp phát vùng nhớ 
        void FreeMemory(); // giải phóng vùng nhớ
    public:
        CMyMatrix(); // tạo ma trận rỗng 
        CMyMatrix(int rows, int cols); // tạo ma trận với kích thước r c
        CMyMatrix(const CMyMatrix<T> &other); // tạo bản sao 
        ~CMyMatrix(); // phương thức hủy
        CMyMatrix<T> &operator=(const CMyMatrix<T> &other); // toán tử gán
        int GetRows() const;
        int GetCols() const;
        T &operator()(int r, int c); // truy xuất và cho phép sửa phần tử tại r, c
        const T &operator()(int r, int c) const; // chỉ đọc phần tử tại r, c cho const
        T GetAt(int r, int c) const; // lấy bản sao giá trị phần tử tại r, c
        bool SetAt(int r, int c, const T &val); // gán giá trị val tại r, c
        void Resize(int newRows, int newCols); // thay đổi kích thước ma trận và bảo toàn dữ liệu cũ trong vùng giao nhau
};

template <typename T>
void CMyMatrix<T>::Allocate(int rows, int cols)
{
    if (rows <= 0 || cols <= 0)
    {
        m_nCols = 0;
        m_nRows = 0;
        m_pGrid = nullptr;
        return;
    }
    m_nRows = rows;
    m_nCols = cols;
    m_pGrid = new T *[m_nRows];
    for (int i = 0; i < m_nRows; ++i)
    {
        m_pGrid[i] = new T[m_nCols]();
    }
}

template <typename T>
void CMyMatrix<T>::FreeMemory()
{
    if (m_pGrid != nullptr)
    {
        for (int i = 0; i < m_nRows; ++i)
        {
            delete[] m_pGrid[i];
        }
        delete[] m_pGrid;
        m_pGrid = nullptr;
    }
    m_nCols = 0;
    m_nRows = 0;
}

template <typename T>
CMyMatrix<T>::CMyMatrix()
{
    m_pGrid = nullptr;
    m_nRows = 0;
    m_nCols = 0;
}

template <typename T>
CMyMatrix<T>::CMyMatrix(int rows, int cols)
{
    m_pGrid = nullptr;
    Allocate(rows, cols);
}

template <typename T>
CMyMatrix<T>::CMyMatrix(const CMyMatrix<T> &other)
{
    m_pGrid = nullptr;
    Allocate(other.m_nRows, other.m_nCols);
    for (int i = 0; i < m_nRows; ++i)
        for (int j = 0; j < m_nCols; ++j)
            m_pGrid[i][j] = other.m_pGrid[i][j];
}

template <typename T>
CMyMatrix<T>::~CMyMatrix()
{
    FreeMemory();
}

template <typename T>
CMyMatrix<T> &CMyMatrix<T>::operator=(const CMyMatrix<T> &other)
{
    if (this == &other)
    {
        return *this;
    }
    FreeMemory();
    Allocate(other.m_nRows, other.m_nCols);
    for (int i = 0; i < m_nRows; ++i)
    {
        for (int j = 0; j < m_nCols; ++j)
        {
            m_pGrid[i][j] = other.m_pGrid[i][j];
        }
    }
    return *this;
}

template <typename T>
int CMyMatrix<T>::GetRows() const
{
    return m_nRows;
}

template <typename T>
int CMyMatrix<T>::GetCols() const
{
    return m_nCols;
}

template <typename T>
T &CMyMatrix<T>::operator()(int r, int c)
{
    if (r < 0 || r >= m_nRows || c < 0 || c >= m_nCols)
    {
        throw std::out_of_range("Toạ độ không hợp lệ!");
    }
    return m_pGrid[r][c];
}

template <typename T>
const T &CMyMatrix<T>::operator()(int r, int c) const
{
    if (r < 0 || r >= m_nRows || c < 0 || c >= m_nCols)
    {
        throw std::out_of_range("Toạ độ không hợp lệ!");
    }
    return m_pGrid[r][c];
}

template <typename T>
T CMyMatrix<T>::GetAt(int r, int c) const
{
    if (r < 0 || r >= m_nRows || c < 0 || c >= m_nCols)
    {
        throw std::out_of_range("Toạ độ không hợp lệ!");
    }
    return m_pGrid[r][c];
}

template <typename T>
bool CMyMatrix<T>::SetAt(int r, int c, const T &val)
{
    if (r < 0 || r >= m_nRows || c < 0 || c >= m_nCols)
    {
        return 0;
    }
    m_pGrid[r][c] = val;
    return true;
}

template <typename T>
void CMyMatrix<T>::Resize(int newRows, int newCols)
{
    if (newRows == m_nRows && newCols == m_nCols)
    {
        return;
    }
    if (newRows <= 0 || newCols <= 0)
    {
        FreeMemory();
        return;
    }
    T **newGrid = new T *[newRows];
    for (int i = 0; i < newRows; ++i)
    {
        newGrid[i] = new T[newCols]();
    }
    int minRows = (m_nRows < newRows) ? m_nRows : newRows;
    int minCols = (m_nCols < newCols) ? m_nCols : newCols;
    for (int i = 0; i < minRows; ++i)
    {
        for (int j = 0; j < minCols; ++j)
        {
            newGrid[i][j] = m_pGrid[i][j];
        }
    }
    FreeMemory();
    m_pGrid = newGrid;
    m_nRows = newRows;
    m_nCols = newCols;
}

#endif
