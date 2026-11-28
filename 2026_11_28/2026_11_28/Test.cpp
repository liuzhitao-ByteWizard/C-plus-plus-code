#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
using namespace std;

//int x = 0;
//// 捕捉列表必须为空，因为全局变量不用捕捉就可以用，没有可被捕捉的变量
//auto func1 = []()
//    {
//        x++;
//    };

//int main()
//{
//    // 只能用当前lambda局部域和捕捉的对象和全局对象
//    //int a = 0, b = 1, c = 2, d = 3;
//    //auto func1 = [a, &b]
//    //    {
//    //        //传值捕捉，本质上就是一种拷贝
//    //        // 值捕捉的变量不能修改，引用捕捉的变量可以修改
//    //        //a++;
//    //        b++;
//    //        int ret = a + b;
//    //        return ret;
//    //    };
//    //cout << func1() << endl;
//
//    //// 隐式值捕捉
//    //// 用了哪些变量就捕捉哪些变量
//    //auto func2 = [=] //传值捕捉
//    //    {
//    //        //a = 1; 
//    //        int ret = a + b + c;
//    //        return ret;
//    //    };
//    //cout << func2() << endl;
//
//    //// 隐式引用捕捉
//    //// 用了哪些变量就捕捉哪些变量
//    //auto func3 = [&]
//    //    {
//    //        a++;
//    //        c++;
//    //        d++;
//    //    };
//    //func3();
//    //cout << a << " " << b << " " << c << " " << d << endl;
//
//    //// 混合捕捉1
//    ////当前都是传引用捕捉，除了a,b是传值捕捉（加上const 属性）
//    //auto func4 = [&, a, b]
//    //    {
//    //        //a++;
//    //        //b++;
//    //        c++;
//    //        d++;
//
//    //        return a + b + c + d;
//    //    };
//    //func4();
//    //cout << a << " " << b << " " << c << " " << d << endl;
//
//    //// 混合捕捉1
//    //auto func5 = [=, &a, &b]
//    //    {
//    //        a++;
//    //        b++;
//    //        /*c++;
//    //        d++;*/
//
//    //        return a + b + c + d;
//    //    };
//    //func5();
//    //cout << a << " " << b << " " << c << " " << d << endl;
//
//    //// 局部的静态和全局变量不能捕捉，也不需要捕捉
//    //static int m = 0;
//
//    //auto func6 = []
//    //    {
//    //        int ret = x + m;
//    //        return ret;
//    //    };
//
//    // 传值捕捉本质是一种拷贝,并且被const修饰了
//    // mutable相当于去掉const属性，可以修改了
//    // 但是修改了不会影响外面被捕捉的值，因为是一种拷贝
//    //auto func7 = [=]()mutable
//    //    {
//    //        a++;
//    //        b++;
//    //        c++;
//    //        d++;
//
//    //        return a + b + c + d;
//    //    };
//    //cout << func7() << endl;
//    //cout << a << " " << b << " " << c << " " << d << endl;
//
//    return 0;
//}

//class Rate
//{
//public:
//    Rate(double rate)
//        : _rate(rate)
//    {
//    }
//
//    //仿函数
//    double operator()(double money, int year)
//    {
//        return money * _rate * year;
//    }
//
//private:
//    double _rate;
//};

//int main()
//{
//    double rate = 0.49;
//
//    // lambda
//    auto r2 = [&](double money, int year) {
//        return money * rate * year;
//        };
//
//    // 函数对象
//    Rate r1(rate);
//    r1(10000, 2);
//    r2(10000, 2);
//
//    auto func1 = [] {
//        cout << "hello world" << endl;
//        };
//    func1();
//
//    return 0;
//}

//#include <functional>
//
//int f(int a, int b)
//{
//    return a + b;
//}
//
//struct Functor
//{
//public:
//    int operator() (int a, int b)
//    {
//        return a + b;
//    }
//};
//
class Plus
{
public:
    Plus(int n = 10)
        : _n(n)
    {
    }

    // 静态成员函数：没有隐含的 this 指针
    static int plusi(int a, int b)
    {
        return a + b;
    }

    // 普通成员函数：第一个参数隐含为 Plus* this
    double plusd(double a, double b)
    {
        return (a + b) * _n;
    }

private:
    int _n;
};
//
//int main()
//{
//    // 包装静态成员函数
//    // 需指定类域（静态成员函数 & 可省略，但建议统一加 & 与普通成员函数保持一致）
//    // 无 this 指针，签名与普通函数一致
//    function<int(int, int)> f4 = &Plus::plusi;
//    cout << f4(1, 1) << endl;
//
//    // 包装普通成员函数
//    // 注意：1. 必须指定类域且前面加 & 取成员函数地址
//    //      2. 存在隐含的 this 指针，需在签名第一个参数显式指定对象指针或对象本身
//    Plus pd;
//
//    // 方式一：第一个参数为对象指针（调用时传 &pd，无对象拷贝）
//    function<double(Plus*, double, double)> f5 = &Plus::plusd;
//    cout << f5(&pd, 1.1, 1.1) << endl;
//
//    // 方式二：第一个参数为对象值（调用时传对象，会触发拷贝；也可传匿名对象 Plus()）
//    function<double(Plus, double, double)> f6 = &Plus::plusd;
//    cout << f6(pd, 1.1, 1.1) << endl;
//    cout << f6(pd, 1.1, 1.1) << endl;
//
//    // 方式三（推荐）：第一个参数为对象右值引用（调用时传 move(pd) 或匿名对象 Plus()，避免拷贝）
//    function<double(Plus&&, double, double)> f7 = &Plus::plusd;
//    cout << f7(move(pd), 1.1, 1.1) << endl;
//    cout << f7(Plus(), 1.1, 1.1) << endl;
//
//    return 0;
//}

//#include<functional>
//
//using placeholders::_1;
//using placeholders::_2;
//using placeholders::_3;
//
//int Sub(int a, int b)
//{
//	return (a - b) * 10;
//}
//
//int SubX(int a, int b, int c)
//{
//	return (a - b - c) * 10;
//}
//
//int main()
//{
//    //auto sub1 = bind(Sub, _1, _2);
//    //cout << sub1(10, 5) << endl;
//
//    //auto sub2 = bind(Sub, _2, _1);
//    //cout << sub2(10, 5) << endl;
//
//    auto sub3 = bind(Sub, 100, _1);
//    cout << sub3(5) << endl;
//
//    auto sub4 = bind(Sub, _1, 100);
//    cout << sub4(5) << endl;
//
//    // 分别绑死第123个参数
//    auto sub5 = bind(SubX, 100, _1, _2);
//    cout << sub5(5, 1) << endl;
//
//    auto sub6 = bind(SubX, _1, 100, _2);
//    cout << sub6(5, 1) << endl;
//
//    auto sub7 = bind(SubX, _1, _2, 100);
//    cout << sub7(5, 1) << endl;
//
//    // 成员函数对象进行绑死，就不需要每次都传递了
//    function<double(Plus&&, double, double)> f6 = &Plus::plusd;
//    Plus pd;
//    cout << f6(move(pd), 1.1, 1.1) << endl;
//    cout << f6(Plus(), 1.1, 1.1) << endl;
//
//    // bind一般用于，绑死一些固定参数
//    function<double(double, double)> f7 = bind(&Plus::plusd, Plus(), _1, _2);
//    cout << f7(1.1, 1.1) << endl;
//
//    // 计算复利的lambda
//    auto func1 = [](double rate, double money, int year)->double {
//        double ret = money;
//        for (int i = 0; i < year; i++)
//        {
//            ret += ret * rate;
//        }
//
//        return ret - money;
//        };
//
//    // 绑死一些参数，实现出支持不同年华利率，不同金额和不同年份计算出复利的结算利息
//    function<double(double)> func3_1_5 = bind(func1, 0.015, _1, 3);
//    function<double(double)> func5_1_5 = bind(func1, 0.015, _1, 5);
//    function<double(double)> func10_2_5 = bind(func1, 0.025, _1, 10);
//    function<double(double)> func20_20 = bind(func1, 0.20, _1, 30);
//
//    cout << func3_1_5(1000000) << endl;
//    cout << func5_1_5(1000000) << endl;
//    cout << func10_2_5(1000000) << endl;
//    cout << func20_20(1000000) << endl;
//
//    return 0;
//
//}

double Divide(int a, int b)
{

    // 当b == 0时抛出异常
    if (b == 0)
    {
        string s("Divide by zero condition!");
        throw s;
    }
    else
    {
        return ((double)a / (double)b);
    }
    return 0;
}

void Func()
{
    int len, time;
    cin >> len >> time;

    try
    {
        cout << Divide(len, time) << endl;
    }
    catch (const char* errmsg) //匹配
    {
        cout << errmsg << endl;
    }

    cout << __FUNCTION__ << ":" << __LINE__ << "行执行" << endl;
}

int main()
{
    while (1)
    {
        try
        {
            Func();
        }
        catch (const string& errmsg)
        {
            cout << errmsg << endl;
        }
    }

    return 0;
}



