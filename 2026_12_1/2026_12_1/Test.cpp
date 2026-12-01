#define _CRT_SECURE_NO_WARNINGS
#include <iostream>

using namespace std;

// 1. 函数模板形式的删除器：用于释放 new[] 分配的数组
template<class T>
void DeleteArrayFunc(T* ptr)
{
	delete[] ptr;
}

// 2. 仿函数（函数对象）形式的删除器：用于释放 new[] 分配的数组
template<class T>
class DeleteArray
{
public:
	void operator()(T* ptr)
	{
		delete[] ptr;
	}
};

template<class T>
class SmartPtr
{
public:
	// RAII
	SmartPtr(T* ptr)
		:_ptr(ptr)
	{
	}
	~SmartPtr()
	{
		cout << "delete[] " << _ptr << endl;
		delete[] _ptr;
	}
	// 重载运算符，模拟指针的行为，方便访问资源
	T& operator*()
	{
		return *_ptr;
	}
	T* operator->()
	{
		return _ptr;
	}
	T& operator[](size_t i)
	{
		return _ptr[i];
	}
private:
	T* _ptr;
};

struct Date
{
	int _year;
	int _month;
	int _day;

	Date(int year = 1, int month = 1, int day = 1)
		:_year(year)
		, _month(month)
		, _day(day)
	{
	}

	~Date()
	{
		cout << "~Date()" << endl;
	}
};

class Fclose
{
public:
	void operator()(FILE* ptr)
	{
		cout << "fclose:" << ptr << endl;
		fclose(ptr);
	}
};

class Free
{
public:
	void operator()(void* ptr)
	{
		cout << "free:" << ptr << endl;
		free(ptr);
	}
};

//int main() {
//	shared_ptr<int> sp1(new int(10));
//	shared_ptr<int> sp2(sp1);
//	shared_ptr<int> sp3(sp2);
//	
//	shared_ptr<int> sp4(new int(100));
//	//修改sp4的指向，引用计数-1 ， 由于sp4指向的空间的引用计数为1，所以sp4所在的空间释放
//	//sp4 = move(sp3); //sp1/sp2/sp3指向同一块空间，引用计数+1 ， sp3置空
//	sp3 = move(sp4); //sp1/sp2/sp3指向同一块空间，引用计数不变
//	//修改sp3的指向，引用计数-1 ， sp4置空
//	return 0;
//}

//int main() {
//	// 不支持隐式类型转换
//	//unique_ptr<int> sp2 = new int(10); // 不支持单参数的隐式类型转化
//	//unique_ptr<int> sp3(new int(10)); // 支持
//
//	//unique_ptr<Date[]> v(new Date[10]);
//	//unique_ptr<int , Free> v1((int*)malloc(10));
//	//unique_ptr<FILE , Fclose> up4(fopen("Test.cpp", "r"));
//	shared_ptr<int> sp((int*)malloc(10) , Free());
//	//shared_ptr<FILE> up4(fopen("Test.cpp", "r"), Fclose());
//	shared_ptr<FILE> up4(fopen("Test.cpp", "r"), [](FILE* ptr) {fclose(ptr);});
//	auto it = [](FILE* ptr) {fclose(ptr);};
//	unique_ptr<FILE , decltype(it)> up5(fopen("Test.cpp", "r") , it);
//}

//int main() {
//	shared_ptr<Date> sp1(new Date(2024, 9, 11));
//	shared_ptr<Date> sp2 = make_shared<Date>(2024, 9, 11);
//	auto sp3 = make_shared<Date>(2024, 9, 11);
//
//	Date* ptr = sp1.get();
//	cout << ptr << endl;
//	cout << sp1 << endl;
//	cout << sp1.use_count() << endl;
//	auto sp4(sp1);
//	cout << sp1.use_count() << endl;
//	return 0;
//}

////////////////////////////////////////
#include "shared_ptr.h"

//int main() {
//	//byte::shared_ptr<int> sp1(new int(10));
//	//byte::shared_ptr<int> sp2(sp1);
//	//byte::shared_ptr<int> sp3(new int(20));
//	//sp3 = sp2;
//	//byte::shared_ptr<int> sp4(move(sp3));
//
//	//byte::shared_ptr<Date> sp5(new Date);
//	byte::shared_ptr<FILE> up4(fopen("Test.cpp", "r"), Fclose());
//
//
//	return 0;
//}

struct ListNode
{
	int _data;
	//ListNode* _next; //类类型不能自动转化为自定义类型
	//ListNode* _prev;

	//std::shared_ptr<ListNode> _next;
	//std::shared_ptr<ListNode> _prev;

		// 这里改成weak_ptr，当n1->_next = n2;绑定shared_ptr时
	// 不增加n2的引用计数，不参与资源释放的管理，就不会形成循环引用了
	/*std::weak_ptr<ListNode> _next;
	std::weak_ptr<ListNode> _prev;*/

	std::weak_ptr<ListNode> _next;
	std::weak_ptr<ListNode> _prev;

	~ListNode()
	{
		cout << "~ListNode()" << endl;
	}
};

//int main()
//{
//	// 循环引用 -- 内存泄露
//	std::shared_ptr<ListNode> n1(new ListNode);
//	std::shared_ptr<ListNode> n2(new ListNode);
//
//	cout << n1.use_count() << endl;
//	cout << n2.use_count() << endl;
//	n1->_next = n2;
//	//n2->_prev = n1;
//
//	cout << n1.use_count() << endl;
//	cout << n2.use_count() << endl;
//
//	// weak_ptr不支持管理资源，不支持RAII
//// weak_ptr是专门绑定shared_ptr，不增加它的引用计数，作为一些场景的辅助管理
////std::weak_ptr<ListNode> wp(new ListNode);
//	if (n1->_next.expired()) {
//		cout << "过期" << endl;
//	}
//
//
//	return 0;
//}

int main()
{
	std::shared_ptr<string> sp1(new string("111111"));
	std::shared_ptr<string> sp2(sp1);
	std::weak_ptr<string> wp = sp1;
	cout << wp.expired() << endl; //0
	cout << wp.use_count() << endl; //2

	// sp1和sp2都指向了其他资源，则weak_ptr就过期了
	sp1 = make_shared<string>("222222");
	cout << wp.expired() << endl; //0
	cout << wp.use_count() << endl; //1

	sp2 = make_shared<string>("333333");
	cout << wp.expired() << endl; //1
	cout << wp.use_count() << endl; //0

	return 0;
}




