#ifndef CMYARRAY_H
#define CMYARRAY_H

#include <stdexcept>

template <typename T>
class CMyArray
{
    private:
        T *m_pItems; //phần tử hiện tại
        int m_nSize; //kích thước phần tử hiện tại
        int m_nCapacity; //sức chứa tối đa hiện tại
        void ResizeCapacity(int newCap); //cấp phát mảng mới to hơn
    public:
        CMyArray(); //khởi tạo mảng động với sức chứa ban đầu là 4
        CMyArray(int initCap); //tạo mảng động với sức chứa truyền vào
        CMyArray(const CMyArray<T> &other); //tạo bản sao
        ~CMyArray(); //phương thức huỷ
        CMyArray<T> &operator=(const CMyArray<T> &other); //toán tử gán
        T &operator[](int idx); // bản ko const, có thể đọc, gán, sửa giá trị
        const T &operator[](int idx) const; // bản const dùng cho đối tượng mảng là hằng, chỉ đoc ko sửa
        void PushBack(const T &item);
        void InsertAt(int index, const T &item);
        void RemoveAt(int index);
        void Clear();
        int GetSize() const;
        bool IsEmpty() const;
        void Sort();
};

template <typename T>
void CMyArray<T>::ResizeCapacity(int newCap) //cấp phát mảng mới to hơn
{
    T *newItems = new T[newCap];
    for (int i = 0; i < m_nSize; ++i)
    {
        newItems[i] = m_pItems[i];
    }
    delete[] m_pItems;
    m_pItems = newItems;
    m_nCapacity = newCap;
}

template <typename T>
CMyArray<T>::CMyArray() //khởi tạo mảng động với sức chứa ban đầu là 4
{
    m_nSize = 0;
    m_nCapacity = 4;
    m_pItems = new T[m_nCapacity];
}

template <typename T>
CMyArray<T>::CMyArray(int initCap) //tạo mảng động với sức chứa truyền vào
{
    if (initCap < 1) initCap = 4;
    m_nSize = 0;
    m_nCapacity = initCap;
    m_pItems = new T[m_nCapacity];
}

template <typename T>
CMyArray<T>::CMyArray(const CMyArray<T> &other) //tạo bản sao
{
    m_nSize = other.m_nSize;
    m_nCapacity = other.m_nCapacity;
    m_pItems = new T[m_nCapacity];
    for (int i = 0; i < m_nSize; ++i)
    {
        m_pItems[i] = other.m_pItems[i];
    }
}

template <typename T>
CMyArray<T>::~CMyArray() //phương thức huỷ
{
    delete[] m_pItems;
}

template <typename T>
CMyArray<T> &CMyArray<T>::operator=(const CMyArray<T> &other) //toán tử gán
{
    if (this == &other) //kiểm tra tự gán bản thân
    {
        return *this;
    }
    delete[] m_pItems;
    m_nSize = other.m_nSize;
    m_nCapacity = other.m_nCapacity;
    m_pItems = new T[m_nCapacity];
    for (int i = 0; i < m_nSize; ++i)
    {
        m_pItems[i] = other.m_pItems[i];
    }
    return *this;
}

template <typename T>
T &CMyArray<T>::operator[](int idx) // bản ko const, có thể đọc, gán, sửa giá trị
{
    if (idx < 0 || idx >= m_nSize)
        throw std::out_of_range("Index vượt biên CMyArray");
    return m_pItems[idx];
}

template <typename T>
const T &CMyArray<T>::operator[](int idx) const // bản const dùng cho đối tượng mảng là hằng, chỉ đoc ko sửa
{
    if (idx < 0 || idx >= m_nSize)
        throw std::out_of_range("Index vượt biên CMyArray");
    return m_pItems[idx];
}

template <typename T>
void CMyArray<T>::PushBack(const T &item)
{
    if (m_nSize == m_nCapacity)
        ResizeCapacity(m_nCapacity * 2); //giảm độ phức tạp
    m_pItems[m_nSize] = item;
    ++m_nSize;
}

template <typename T>
void CMyArray<T>::InsertAt(int index, const T &item)
{
    if (index < 0 || index > m_nSize)
        throw std::out_of_range("Vị trí thêm không hợp lệ!");
    if (m_nSize == m_nCapacity)
        ResizeCapacity(m_nCapacity * 2);
    for (int i = m_nSize; i > index; --i)
    {
        m_pItems[i] = m_pItems[i - 1];
    }
    m_pItems[index] = item;
    ++m_nSize;
}

template <typename T>
void CMyArray<T>::RemoveAt(int index)
{
    if (index < 0 || index >= m_nSize)
        throw std::out_of_range("Vị trí xoá không hợp lệ!");
    for (int i = index; i < m_nSize - 1; ++i)
    {
        m_pItems[i] = m_pItems[i + 1];
    }
    m_nSize -= 1;
}

template <typename T>
void CMyArray<T>::Clear()
{
    m_nSize = 0;
}

template <typename T>
int CMyArray<T>::GetSize() const
{
    return m_nSize;
}

template <typename T>
bool CMyArray<T>::IsEmpty() const
{
    return m_nSize == 0;
}

template <typename T>
void CMyArray<T>::Sort()
{
    for (int i = 0; i < m_nSize - 1; ++i)
    {
        bool swapped = false;
        for (int j = 0; j < m_nSize - 1 - i; ++j)
        {
            if (m_pItems[j + 1] < m_pItems[j])
            {
                T temp = m_pItems[j];
                m_pItems[j] = m_pItems[j + 1];
                m_pItems[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

#endif
