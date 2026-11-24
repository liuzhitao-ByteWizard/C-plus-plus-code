#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include "list.h"

using namespace std;

namespace byte
{
    class string
    {
    public:
        typedef char* iterator;
        typedef const char* const_iterator;

        iterator begin()
        {
            return _str;
        }
        iterator end()
        {
            return _str + _size;
        }

        const_iterator begin() const
        {
            return _str;
        }

        const_iterator end() const
        {
            return _str + _size;
        }

        //这里加上const是为了传参时左值和右值都能进行传递
        string(const string& s)
            :_str(nullptr)
        {
            cout << "string(const string& s) -- 拷贝构造" << endl;
            reserve(s._capacity);
            for (auto ch : s)
            {
                push_back(ch);
            }
        }

        //移动构造函数
        //右值的本质属性还是左值-可以交换资源
        string(string&& s) {
            cout << "string(string&& s) -- 移动构造" << endl;
            swap(s);
        }

        string(const char* str = "")
            :_size(strlen(str))
            , _capacity(_size)
        {
            cout << "string(char* str)-构造" << endl;
            _str = new char[_capacity + 1];
            strcpy(_str, str);
        }

        //加上const，左值右值都可以进行传递
        string& operator=(const string& s)
        {
            cout << "string& operator=(const string& s) -- 拷贝赋值" << endl;
            if (this != &s)
            {
                _str[0] = '\0';
                _size = 0;
                reserve(s._capacity);
                for (auto ch : s)
                {
                    push_back(ch);
                }
            }
            return *this;
        }

        string& operator=(string&& s) {
            cout << "string& operator=(string&& s) -- 移动赋值" << endl;
            swap(s);
            return *this;
        }

        void swap(string& s)
        {
            ::swap(_str, s._str);
            ::swap(_size, s._size);
            ::swap(_capacity, s._capacity);
        }

        ~string()
        {
            cout << "~string() -- 析构" << endl;
            delete[] _str;
            _str = nullptr;
        }

        char& operator[](size_t pos)
        {
            assert(pos < _size);
            return _str[pos];
        }


        void reserve(size_t n)
        {
            if (n > _capacity)
            {
                char* tmp = new char[n + 1];
                if (_str)
                {
                    strcpy(tmp, _str);
                    delete[] _str;
                }
                _str = tmp;
                _capacity = n;
            }
        }

        void push_back(char ch)
        {
            if (_size == _capacity)
            {
                size_t newcapacity = _capacity == 0 ? 4 : _capacity * 2;
                reserve(newcapacity);
            }

            _str[_size] = ch;
            ++_size;
            _str[_size] = '\0';
        }

        string& operator+=(char ch)
        {
            push_back(ch);
            return *this;
        }

        const char* c_str() const
        {
            return _str;
        }

        size_t size() const
        {
            return _size;
        }
    private:
        char* _str = nullptr;
        size_t _size = 0;
        size_t _capacity = 0;
    };
}

//int main()
//{
//    std::list<byte::string> lt;
//    cout << "************************" << endl;
//
//    byte::string s1("111111111111111111111");
//    lt.push_back(s1);
//    cout << "************************" << endl;
//
//    lt.push_back(byte::string("2222222222222222222222222222"));
//    cout << "************************" << endl;
//
//    lt.push_back("333333333333333333333333333");
//    cout << "************************" << endl;
//
//    lt.push_back(move(s1));
//    cout << "************************" << endl;
//
//    return 0;
//}

//// 由于引用折叠限定，f1实例化以后总是一个左值引用
//template<class T>
//void f1(T& x)
//{
//}
//
//// 由于引用折叠限定，f2实例化后可以是左值引用，也可以是右值引用 - 万能引用
//template<class T>
//void f2(T&& x)
//{
//}
//
//int main()
//{
//    typedef int& lref;
//    typedef int&& rref;
//    int n = 0;
//
//    lref& r1 = n;  // r1 的类型是 int&
//    lref&& r2 = n; // r2 的类型是 int&
//    rref& r3 = n;  // r3 的类型是 int&
//    rref&& r4 = 1; // r4 的类型是 int&&
//
//    // 没有折叠->实例化为void f1(int& x)
//    f1<int>(n); //左值
//    //f1<int>(0); // 报错 左值不能引用右值
//
//    // 折叠->实例化为void f1(int& x)
//    f1<int&>(n); //左值
//    //f1<int&>(0); // 报错
//
//    // 折叠->实例化为void f1(int& x)
//    f1<int&&>(n);
//    //f1<int&&>(0); // 报错
//
//    // 折叠->实例化为void f1(const int& x)
//    f1<const int&>(n); //折叠后，依然具有const属性
//    f1<const int&>(0);
//
//    // 折叠->实例化为void f1(const int& x)
//    f1<const int&&>(n);
//    f1<const int&&>(0);
//
//    // 没有折叠->实例化为void f2(int&& x)
//    //f2<int>(n);   // 报错
//    f2<int>(0);
//
//    // 折叠->实例化为void f2(int& x)
//    f2<int&>(n);
//    //f2<int&>(0);  // 报错
//
//    // 折叠->实例化为void f2(int&& x)
//    //f2<int&&>(n); // 报错
//    f2<int&&>(0);
//
//    return 0;
//}

//template<class T>
//void Function(T&& t)
//{
//    int a = 0;
//    T x = a;
//    x++;
//    cout << &a << endl;
//    cout << &x << endl << endl;
//}
//
//int main()
//{
//    // 10是右值，推导出T为int，模板实例化为void Function(int&& t)
//    Function(10);            // 右值
//
//    int a;
//    // a是左值，推导出T为int&，引用折叠，模板实例化为void Function(int& t)
//    Function(a);             // 左值
//
//    // std::move(a)是右值，推导出T为int，模板实例化为void Function(int&& t)
//    Function(std::move(a));  // 右值
//
//    const int b = 8;
//    // b是左值，推导出T为const int&，引用折叠，模板实例化为void Function(const int& t)
//    // 所以Function内部会编译报错，x不能++
//    Function(b);             // const 左值
//
//    // std::move(b)是右值，推导出T为const int，模板实例化为void Function(const int&& t)
//    // 所以Function内部会编译报错，x不能++
//    Function(std::move(b));  // const 右值
//
//    return 0;
//}

// void push_back (const value_type& val);
// void push_back (value_type&& val);
// iterator insert (const_iterator position, value_type&& val);
// iterator insert (const_iterator position, const value_type& val);

// void push_back (const value_type& val);
// void push_back (value_type&& val);
// iterator insert (const_iterator position, value_type&& val);
// iterator insert (const_iterator position, const value_type& val);

//

int main() {
    int b = 0;
    int&& a = move(b);
    int& c = a;
}
