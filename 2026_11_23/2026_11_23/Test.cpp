#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <list>

using namespace std;

////int Add(int& x, int& y) 右值不能当作左值的引用，需要加上const
//int Add(const int& x, const int& y) {
//	return x + y;
//}
//
//
//int main() {
//	int&& h = Add(1, 2); //传的是右值
//
//	int c = 0;
//	int&& d = (std::move)(c);
//	return 0;
//}

//template <class _Ty>
//remove_reference_t<_Ty>&& move(_Ty&& _Arg)
//{   // forward _Arg as movable
//    return static_cast<remove_reference_t<_Ty>&&>(_Arg);
//}

//int main()
//{
//    // 左值：可以取地址
//    // 以下的p、b、c、*p、s、s[0]就是常见的左值
//    int* p = new int(0);
//    int b = 1;
//    const int c = b;
//    *p = 10;
//    string s("111111");
//    s[0] = 'x';
//    double x = 1.1, y = 2.2;
//
//    // 右值引用给右值取别名
//    int&& rr1 = 10;
//    double&& rr2 = x + y;
//    double&& rr3 = fmin(x, y);
//    string&& rr4 = string("11111");
//    
//    cout << &rr1 << endl;
//
//    // 这里要注意的是，rr1的属性是左值，所以不能再被右值引用绑定，除非move一下
//    int& r6 = rr1;
//    // int&& rrx6 = rr1;
//    int&& rrx6 = std::move(rr1);
//
//    return 0;
//}

//class A {
//public:
//    ~A() {
//        cout << "~A()" << endl;
//    }
//private:
//    int _n;
//};
//
//
//int main()
//{
//
//    A&& a = A(); //这里延长了生命周期
//    const A& b = A();
//    return 0;
//}

////void f(int& x)
////{
////    std::cout << "左值引用重载 f(" << x << ")\n";
////}
//
//void f(const int& x)
//{
//    std::cout << "到 const 的左值引用重载 f(" << x << ")\n";
//}
//
//void f(int&& x)
//{
//    std::cout << "右值引用重载 f(" << x << ")\n";
//}
//
//int main()
//{
//    int i = 1;
//    const int ci = 2;
//
//    f(i);  //void f(int& x)
//    f(ci); //void f(const int&)
//    f(3);  //f(int&&)
//    f(std::move(i)); //f(int&&)
//    int&& x = 1;
//    f(x);  //只要是变量名，属性就是左值
//    f(std::move(x)); 
//    return 0;
//}
#include<assert.h>
#include<string.h>
#include<algorithm>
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
//    
//    byte::string s1("xxxxx");
//    // 拷贝构造
//    byte::string s2 = s1; 
//    // 构造+移动构造，优化后直接构造
//    byte::string s3 = byte::string("yyyyy");
//    // 移动构造
//    byte::string s4 = s1;
//
//    //赋值
//    //s1 = s2;
//
//    //移动复制
//    s1 = std::move(s2);
//
//    cout << "******************************" << endl;
//
//    return 0;
//}

//namespace byte
//{
//    string addStrings(string num1, string num2)
//    {
//        string str;
//        int end1 = num1.size() - 1, end2 = num2.size() - 1;
//        int next = 0;
//        while (end1 >= 0 || end2 >= 0)
//        {
//            int val1 = end1 >= 0 ? num1[end1--] - '0' : 0;
//            int val2 = end2 >= 0 ? num2[end2--] - '0' : 0;
//
//            int ret = val1 + val2 + next;
//            next = ret / 10;
//            ret = ret % 10;
//
//            str += ('0' + ret);
//        }
//
//        if (next == 1)
//            str += '1';
//
//        reverse(str.begin(), str.end());
//
//        cout << "******************************" << endl;
//
//        return str;
//    }
//}

// 场景1
//int main()
//{
//    byte::string ret = byte::addStrings("11111", "2222");
//    cout << ret.c_str() << endl;
//
//    return 0;
//}

//// 场景2
//int main()
//{
//    byte::string ret;
//    ret = byte::addStrings("11111", "2222");
//    cout << ret.c_str() << endl;
//
//    return 0;
//}

// void push_back (const value_type& val);
// void push_back (value_type&& val);
// iterator insert (const_iterator position, value_type&& val);
// iterator insert (const_iterator position, const value_type& val);

//int main()
//{
//    std::list<byte::string> lt;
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

#include "list.h"

int main() {
    byte::list<byte::string> lt;
    cout << "************************" << endl;
    byte::string s1("111111111111111111111");
    lt.push_back(s1);
    cout << "************************" << endl;
    lt.push_back(byte::string("2222222222222222222222222222"));
    cout << "************************" << endl;
    lt.push_back("333333333333333333333333333");
    cout << "************************" << endl;
    lt.push_back(move(s1));
    cout << "************************" << endl;
    return 0;
}










