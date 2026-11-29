#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
using namespace std;

//double Divide(int a, int b)
//{
//	// 当b == 0时抛出异常
//	try
//	{
//		// 当b == 0时抛出异常
//		if (b == 0)
//		{
//			string s("Divide by zero condition!");
//			throw s;
//		}
//		else
//		{
//			return ((double)a / (double)b);
//		}
//	}
//	catch (int errid)
//	{
//		cout << errid << endl;
//	}
//}
//
//void Func()
//{
//	int len, time;
//	cin >> len >> time;
//	cout << Divide(len, time) << endl;
//}
//
//int main()
//{
//	while (1) {
//		try
//		{
//			Func();
//		}
//		catch (const string& errmsg)
//		{
//			cout << errmsg << endl;
//		}
//		catch (const int errmsg)
//		{
//			cout << errmsg << endl;
//		}
//		catch (const double errmsg)
//		{
//			cout << errmsg << endl;
//		}
//		catch (const float errmsg)
//		{
//			cout << errmsg << endl;
//		}
//		cout << "11111111111111" << endl;
//		cout << "11111111111111" << endl;
//	}
//	return 0;
//}

#include <iostream>
#include <string>
#include <thread>
#include <ctime>
using namespace std;

// 实际使用场景：
// 大型服务通常会拆成多个模块（这里模拟 HttpServer -> CacheMgr -> SQLMgr 三层调用），
// 各模块出错时要记录的信息不同，如果各自乱抛异常，外层根本没法统一处理。
// 常规做法是设计一套异常继承体系：定义一个异常基类，各模块派生自己的子类并补充专属数据，
// 外层只需要统一捕获基类，再配合多态就能打印出对应模块的详细报错。
class Exception
{
public:
    Exception(const string& errmsg, int id)
        : _errmsg(errmsg)
        , _id(id)
    {
    }

    // 设为虚函数，方便各个子类重写，后面在 catch 里靠多态拿到各自模块的报错内容
    virtual string what() const
    {
        return _errmsg;
    }

    int getid() const
    {
        return _id;
    }

protected:
    string _errmsg; // 公共信息：错误描述
    int _id;        // 公共信息：错误码
};

// 数据库模块异常：继承基类，并扩展出自己专属的 _sql 字段
class SqlException : public Exception
{
public:
    SqlException(const string& errmsg, int id, const string& sql)
        : Exception(errmsg, id)
        , _sql(sql)
    {
    }

    // 重写基类虚函数，把出错的 SQL 语句一起拼进错误信息里
    virtual string what() const
    {
        string str = "SqlException:";
        str += _errmsg;
        str += "->";
        str += _sql;
        return str;
    }

private:
    const string _sql;
};

// 缓存模块异常
class CacheException : public Exception
{
public:
    CacheException(const string& errmsg, int id)
        : Exception(errmsg, id)
    {
    }

    // 重写 what()，按缓存模块的格式输出报错
    virtual string what() const
    {
        string str = "CacheException:";
        str += _errmsg;
        return str;
    }
};

// HTTP 模块异常：扩展出请求类型 _type（如 get / post）
class HttpException : public Exception
{
public:
    HttpException(const string& errmsg, int id, const string& type)
        : Exception(errmsg, id)
        , _type(type)
    {
    }

    // 重写 what()，带上具体的请求方式
    virtual string what() const
    {
        string str = "HttpException:";
        str += _type;
        str += ":";
        str += _errmsg;
        return str;
    }

private:
    const string _type;
};

// 下面三个函数模拟实际项目中的多层调用：HttpServer -> CacheMgr -> SQLMgr
// 哪一层出错就直接抛对应的子类异常，不用像传统写法那样每层都靠返回值层层向上传错误码
void SQLMgr()
{
    if (rand() % 7 == 0)
    {
        throw SqlException("权限不足", 100, "select * from name = '张三'");
    }
    else
    {
        cout << "SQLMgr 调用成功" << endl;
    }
}

void CacheMgr()
{
    if (rand() % 5 == 0)
    {
        throw CacheException("权限不足", 100);
    }
    else if (rand() % 6 == 0)
    {
        throw CacheException("数据不存在", 101);
    }
    else
    {
        cout << "CacheMgr 调用成功" << endl;
    }

    SQLMgr();
}

void HttpServer()
{
    if (rand() % 3 == 0)
    {
        throw HttpException("请求资源不存在", 100, "get");
    }
    else if (rand() % 4 == 0)
    {
        throw HttpException("权限不足", 101, "post");
    }
    else
    {
        cout << "HttpServer调用成功" << endl;
    }

    CacheMgr();
}



//int main()
//{
//    srand(time(0));
//
//    while (1)
//    {
//        this_thread::sleep_for(chrono::seconds(1));
//
//        try
//        {
//            HttpServer();
//        }
//        // 底层抛出的都是子类对象（Sql/Cache/HttpException），
//        // 这里利用“派生类 -> 基类”和“非 const -> const（权限缩小）”的转换规则，
//        // 用一个基类 const 引用就能把所有模块的异常统一接住，不需要写一堆 catch
//        catch (const Exception& e)
//        {
//            // 多态：基类引用 e 调用重写的虚函数 what()，
//            // 实际抛的是哪个子类，就会自动调哪个子类的 what()，精准打印对应模块的报错详情
//            cout << e.what() << endl;
//        }
//        // 兜底捕获：防止有没按规范继承 Exception 的未知异常漏出来，把整个服务直接搞崩
//        catch (...)
//        {
//            cout << "Unknown Exception" << endl;
//        }
//    }
//
//    return 0;
//}


// 下面程序模拟展示了聊天时发送消息，发送失败捕获异常，但是可能在
// 电梯地下室等场景手机信号不好，则需要多次尝试，如果多次尝试都发
// 送不出去，则需要捕获异常再重新抛出，其次如果不是网络差导致的
// 错误，捕获后也要重新抛出。
void _SeedMsg(const string& s)
{
    if (rand() % 2 == 0)
    {
        throw HttpException("网络不稳定，发送失败", 102, "put");
    }
    else if (rand() % 7 == 0)
    {
        throw HttpException("你已经不是对象的好友，发送失败", 103, "put");
    }
    else
    {
        cout << "发送成功" << endl;
    }
}

void SendMsg(const string& s)
{
    // 发送消息失败，则再重试3次
    for (size_t i = 0; i < 4; i++)
    {
        try
        {
            _SeedMsg(s);
            break;
        }
        catch (const Exception& e)
        {
            // 捕获异常，if 中是 102 号错误，网络不稳定，则重新发送
            // 捕获异常，else 中不是 102 号错误，则将异常重新抛出

            if (e.getid() == 102) 
            {
                // 重试三次以后都失败了，则说明网络太差了，重新抛出异常
                if (i == 3)
                    throw; //对象名可以不写

                cout << "开始第" << i + 1 << "次重试" << endl;
            }
            else
            {
                throw;
            }
        }
    }
}

//int main()
//{
//    srand(time(0));
//
//    string str;
//    while (cin >> str)
//    {
//        try
//        {
//            SendMsg(str);
//        }
//        catch (const Exception& e)
//        {
//            //指向谁，调用谁（多态）
//            cout << e.what() << endl << endl;
//        }
//        catch (...) //用来保底的
//        {
//            cout << "Unknown Exception" << endl;
//        }
//    }
//
//    return 0;
//}

//double Divide(int a, int b)
//{
//    // 除数为 0 时抛出 const char* 类型的异常
//    if (b == 0)
//    {
//        throw "Division by zero condition!";
//    }
//    return (double)a / (double)b;
//}
//
//// 演示【异常导致资源泄漏】及【拦截释放 + 重新抛出】的补救写法
//void Func() 
//{
//    // 提前在堆上申请了一块内存，正常情况下要等函数末尾的 delete[] array 来释放
//    int* array = new int[10];
//
//    try
//    {
//        int len, time;
//        cin >> len >> time;
//        // 如果这里 Divide 抛异常，且外面没加这个 try/catch，
//        // 执行流会直接跳到 main 的 catch，跳过函数末尾的 delete[] array，造成内存泄漏
//        cout << Divide(len, time) << endl;
//    }
//    // 这里用 catch(...) 拦截所有异常，目的不是“处理业务错误”，纯粹是为了“顺手把内存清理掉”
//    catch (...)
//    {
//        // 先释放前面申请的堆内存，防止泄漏
//        cout << "delete []" << array << endl;
//        delete[] array;
//
//        // 资源清理干净后，原样重新抛出，真正的错误处理还是交给外层 main 去做
//        throw;
//    }
//
//    // 正常分支：没抛异常时，跳过上面的 catch，走到这里正常释放内存
//    cout << "delete []" << array << endl;
//    delete[] array;
//}
//
//int main()
//{
//    try
//    {
//        Func();
//    }
//    // 接住 Func 释放完内存后重新抛出来的字符串异常
//    catch (const char* errmsg)
//    {
//        cout << errmsg << endl;
//    }
//    // 接住标准库异常（比如上面 new int[10] 如果申请内存失败抛出的 bad_alloc）
//    catch (const exception& e)
//    {
//        cout << e.what() << endl;
//    }
//    catch (...)
//    {
//        cout << "Unknown Exception" << endl;
//    }
//
//    cout << noexcept(Func()) << endl;
//
//    return 0;
//}

/////////////////////////////////////////////

template <class T>
struct SmartPtr {
    SmartPtr(T* ptr)
        :_ptr(ptr){}

    ~SmartPtr() {
        cout << "~delete[]" << endl;
        delete[] _ptr;
    }

    T* _ptr;
};


double Divide(int a, int b)
{
    // 除数为 0 时抛出异常
    if (b == 0)
    {
        throw "Divide by zero condition!";
    }
    else
    {
        return (double)a / (double)b;
    }
}

void Func()
{
    // 如果 array1 这里 new 失败抛异常，还没申请到资源，暂时没问题
    SmartPtr<int> array1 = new int[10]; //构造函数
    SmartPtr<int> array2 = new int[10];
    SmartPtr<int> sp1(new int[10]);

    int len, time;
    cin >> len >> time;
    cout << Divide(len, time) << endl;
 
}

int main()
{
    try
    {
        Func();
    }
    catch (const char* errmsg)
    {
        cout << errmsg << endl;
    }
    catch (const exception& e)
    {
        cout << e.what() << endl;
    }
    catch (...)
    {
        cout << "未知异常" << endl;
    }

    return 0;
}