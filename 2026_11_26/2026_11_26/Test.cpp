#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

#include <assert.h>

//// 1. 编译时递归终止函数：参数包为空（0 个参数）时，直接匹配此无参重载
//void ShowList()
//{
//}
//
//// 2. 递归展开函数：每次取出第 1 个参数给 x，其余参数留在参数包 args 中
//template <class T, class... Args>
//void ShowList(T x, Args... args)
//{
//    cout << x << ",";
//    // 展开剩余的 N 个参数继续递归调用：
//    // 第 1 个传给下一层的 x，剩下 N-1 个构成新的参数包
//    ShowList(args...);
//}
//
//// 3. 调用入口：将参数包展开后交给 ShowList 逐层解析
//template <class... Args>
//void Print(Args... args)
//{
//    ShowList(args...); // 若传入 0 个实参，直接匹配无参的 ShowList()
//}
//
//int main()
//{
//    Print();
//    Print(1);
//    Print(1, string("xxxxx"));
//    Print(1, string("xxxxx"), 2.2);
//
//    return 0;
//}

//// 1. 辅助函数：处理参数包中的单个元素（此处为打印），并返回该对象
////    注意：必须有返回值（不能为 void），以便返回值能作为实参传给 Arguments
//template <class T>
//const T& GetArg(const T& x)
//{
//    cout << x << " ";
//    return x;
//}
//
//// 2. 接收函数：空实现，仅用于承接 GetArg(args)... 展开后的实参列表，触发包扩展
//template <class... Args>
//void Arguments(Args... args)
//{
//}
//
//// 3. 调用入口：以函数调用模式展开参数包
//template <class... Args>
//void Print(Args... args)
//{
//    // 编译期将 GetArg(args)... 展开，再将各返回值依次作为实参传给 Arguments
//    Arguments(GetArg(args)...);
//}
//
//// 调用 Print(1, string("xxxxx"), 2.2) 时，编译期实例化等价于：
//// void Print(int x, string y, double z)
//// {
////     Arguments(GetArg(x), GetArg(y), GetArg(z));
//// }
//
//int main()
//{
//    Print(1, string("xxxxx"), 2.2);
//
//    return 0;
//}

namespace byte {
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

		string(const char* str = "")
			:_size(strlen(str))
			, _capacity(_size)
		{
			cout << "string(char* str)-构造" << endl;
			_str = new char[_capacity + 1];
			strcpy(_str, str);
		}

		void swap(string& tmp)
		{
			::swap(_str, tmp._str);
			::swap(_size, tmp._size);
			::swap(_capacity, tmp._capacity);
		}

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

		string(string&& s) {
			cout << "string(string&& s) -- 移动构造" << endl;
			swap(s);
		}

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

		//  s1 = move(s2)
		string& operator=(string&& s)
		{
			clear();
			cout << "string& operator=(string&& s) -- 移动赋值" << endl;
			swap(s);

			return *this;
		}

		~string()
		{
			cout << "~string() -- 析构" << endl;
			delete[] _str;
			_str = nullptr;
		}

		void clear() {
			_str[0] = '\0';
			_size = 0;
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
			if (_size >= _capacity)
			{
				size_t newcapacity = _capacity == 0 ? 4 : _capacity *
					2;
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

namespace byte {

	template<class T>
	struct list_node {
		list_node<T>* _next;
		list_node<T>* _prev;
		T _val;

		list_node(const T& x)
			:_next(nullptr)
			, _prev(nullptr)
			, _val(x) {
		}

		list_node(T&& x = T())
			:_next(nullptr)
			, _prev(nullptr)
			, _val(move(x)) {
		}

		template <class ...Args>
		list_node(Args&&... args)
			:_next(nullptr)
			, _prev(nullptr)
			, _val(std::forward<Args>(args)...) {
		}
	};

	// Node*不支持迭代器功能,类封装他，重载运算符
	template<class T, class Ref, class Ptr>
	struct list_iterator {
		typedef list_node<T> Node;
		typedef list_iterator<T, Ref, Ptr> Self;
		Node* _node;
		list_iterator(Node* node)
			:_node(node) {
		}

		Ref operator*() {
			return _node->_val;
		}

		Ptr operator->() {
			return &_node->_val;
		}

		Self& operator++() {
			_node = _node->_next;
			return *this;
		}

		Self& operator--() {
			_node = _node->_prev;
			return *this;
		}

		Self operator++(int) {
			Self tmp(*this);
			_node = _node->_next;
			return tmp;
		}

		Self operator--(int) {
			Self tmp(*this);
			_node = _node->_prev;
			return tmp;
		}

		bool operator!=(const Self& it) const {
			return _node != it._node;
		}

		bool operator==(const Self& it) const {
			return _node != it._node;
		}
	};

	template<class T>
	class list {
		typedef list_node<T> Node;
	public:
		//typedef Node* iterator; // 不支持迭代器功能
		//typedef list_iterator<T> iterator;  // 类封装Node*,达到迭代器的功能
		//typedef list_const_iterator<T> const_iterator;  // 类封装Node*,达到迭代器的功能

		typedef list_iterator<T, T&, T*> iterator;  // 类封装Node*,达到迭代器的功能
		typedef list_iterator<T, const T&, const T*> const_iterator;  // 类封装Node*,达到迭代器的功能

		iterator begin() {
			return iterator(_head->_next);
		}

		iterator end() {
			return iterator(_head);
		}

		const_iterator begin() const {
			return const_iterator(_head->_next);
		}

		const_iterator end() const {
			return const_iterator(_head);
		}

		void empty_init() {
			_head = new Node;
			_head->_next = _head;
			_head->_prev = _head;
			_size = 0;
		}

		list() {
			empty_init();
		}

		list(initializer_list<T> il) {
			empty_init();
			for (auto& e : il) {
				push_back(e);
			}
		}

		// lt2(lt1)
		//list(list<T>& lt){
		list(const list& lt) {
			empty_init();
			for (auto& e : lt) {
				push_back(e);
			}
		}

		// lt2 = lt3
		//list<T>& operator=(list<T> lt) {
		list& operator=(list lt) {
			swap(lt);
			return *this;
		}

		~list() {
			clear();
			delete _head;
			_head = nullptr;
		}

		void swap(list<T>& lt) {
			std::swap(_head, lt._head);
			std::swap(_size, lt._size);
		}

		void clear() {
			iterator it = begin();
			while (it != end()) {
				/*iterator next = it;
				++next;
				erase(it);
				it = next;*/
				// erase以后it失效，erase返回删除位置下一个位置的迭代器
				it = erase(it);
			}
		}

		void push_back(const T& x) {
			insert(end(), x);
		}

		void push_back(T&& x) {
			// 右值引用x的属性是左值，所以需要move一下
			insert(end(), move(x));
		}

		template<class ...Args>
		void emplace_back(Args&&... args) {
			// 右值引用x的属性是左值，所以需要move一下
			emplace(end(), std::forward<Args>(args)...);
		}

		void push_front(const T& x) {
			insert(begin(), x);
		}

		// pos之前插入
		void insert(iterator pos, const T& x) {
			Node* cur = pos._node;
			Node* prev = cur->_prev;
			Node* newnode = new Node(x);

			// prev newnode cur;
			prev->_next = newnode;
			newnode->_prev = prev;
			newnode->_next = cur;
			cur->_prev = newnode;
			++_size;
		}

		void insert(iterator pos, T&& x) {
			Node* cur = pos._node;
			Node* prev = cur->_prev;
			Node* newnode = new Node(move(x));

			// prev newnode cur;
			prev->_next = newnode;
			newnode->_prev = prev;
			newnode->_next = cur;
			cur->_prev = newnode;
			++_size;
		}

		template <class ...Args>
		void emplace(iterator pos, Args&&... args) {
			Node* cur = pos._node;
			Node* prev = cur->_prev;
			Node* newnode = new Node(std::forward<Args>(args)...);

			// prev newnode cur;
			prev->_next = newnode;
			newnode->_prev = prev;
			newnode->_next = cur;
			cur->_prev = newnode;
			++_size;
		}

		void pop_back() {
			erase(--end());
		}

		void pop_front() {
			erase(begin());
		}

		iterator erase(iterator pos) {
			assert(pos != end());

			Node* cur = pos._node;
			Node* prev = cur->_prev;
			Node* next = cur->_next;

			prev->_next = next;
			next->_prev = prev;
			delete cur;
			--_size;

			return iterator(next);
		}

	private:
		Node* _head;
		size_t _size;
	};

}


#include <list>
//int main()
//{
//    byte::list<byte::string> lt;
//    // 传左值，跟push_back一样，走拷贝构造
//    byte::string s1("111111111111"); 
//    lt.emplace_back(s1);
//    cout << "*********************************" << endl;
//
//    // 右值，跟push_back一样，走移动构造
//    lt.emplace_back(move(s1));
//    cout << "*********************************" << endl;
//
//    // 直接把构造string参数包往下传，直接用string参数包构造string
//    // 这里达到的效果是push_back做不到的
//	lt.emplace_back("111111111111"); //在函数的可变参数模板中，编译器在编译的时候就自动推导成const char*
//	lt.push_back("111111111111"); 
//    cout << "*********************************" << endl;
//
//    byte::list<std::pair<byte::string, int>> lt1;
//    // 跟push_back一样
//    // 构造pair + 拷贝/移动构造pair到list的节点中data上
//    std::pair<byte::string, int> kv("苹果", 1);
//    lt1.emplace_back(kv);
//    cout << "*********************************" << endl;
//
//    // 跟push_back一样
//    lt1.emplace_back(move(kv));
//    cout << "*********************************" << endl;
//
//    /////////////////////////////////////////////////////////////
//    // 直接把构造pair参数包往下传，直接用pair参数包构造pair
//    // 这里达到的效果是push_back做不到的
//	lt1.emplace_back("苹果", 1); //直接构造
//	//lt1.emplace_back({ "苹果", 1 }); // 不支持 
//	//我是模板，走不了隐式类型转化 push_back在list实例化对象中，就已经知道它的类型
//	// 这也不是initializerlist，initializerlist 要求你的数据类型得是一样的
//	cout << "*********************************" << endl;
//	lt1.push_back({ "苹果", 1 }); // 构造+移动构造
//	cout << "*********************************" << endl;
//
//    return 0;
//}

//class Person
//{
//public:
//	Person(const char* name = "", int age = 0)
//		:_name(name)
//		, _age(age)
//	{
//	}
//
//	/*Person(const Person& p)
//		:_name(p._name)
//		,_age(p._age)
//	{}*/
//
//	//Person(const Person& p) = default;
//	//Person(const Person& p) = delete;
//
//
//	/*Person& operator=(const Person& p)
//	{
//		if(this != &p)
//		{
//			_name = p._name;
//			_age = p._age;
//		}
//		return *this;
//	}*/
//
//	/*~Person()
//	{}*/
//
//private:
//	byte::string _name;
//	int _age;
//};

//int main()
//{
//	Person s1;
//	Person s2 = s1;
//	//Person没有写移动构造函数，类中默认生成了一个移动构造函数
//	//Person(Person&& s)
//	Person s3 = std::move(s1);
//	Person s4;
//	//Person没有写移动赋值函数，类中默认生成了一个移动赋值函数
//	//Person& operator=(const Person& s)
//	s4 = std::move(s2);
//
//	return 0;
//}

//int main()
//{
//	// 1. 完整写法的 lambda：[捕获列表](参数列表) -> 返回类型 { 函数体 }
//	auto add1 = [](int x, int y) -> int { return x + y; };
//	cout << add1(1, 2) << endl;
//
//	// 2. 省略写法示例：
//	//    - 捕获列表 [] 为空也不能省略
//	//    - 参数列表为空时可连同 () 一起省略
//	//    - 返回类型可省略，编译器根据 return 自动推导为 int
//	//    - 函数体 {} 即使为空也不能省略
//	auto func1 = []
//		{
//			cout << "hello bit" << endl;
//			return 0;
//		};
//
//	func1();
//
//	// 3. 引用传参、无返回值（省略 -> void）的 lambda
//	int a = 0, b = 1;
//	auto swap1 = [](int& x, int& y)
//		{
//			int tmp = x;
//			x = y;
//			y = tmp;
//		};
//
//	swap1(a, b);
//	cout << a << ":" << b << endl; // 输出：1:0
//
//	return 0;
//}

//struct Goods
//{
//	string _name;  // 名字
//	double _price; // 价格
//	int _evaluate; // 评价
//	// ...
//
//	Goods(const char* str, double price, int evaluate)
//		:_name(str)
//		, _price(price)
//		, _evaluate(evaluate)
//	{
//	}
//};
//
////仿函数
//struct ComparePriceLess
//{
//	bool operator()(const Goods& gl, const Goods& gr)
//	{
//		return gl._price < gr._price;
//	}
//};
//
////仿函数
//struct ComparePriceGreater
//{
//	bool operator()(const Goods& gl, const Goods& gr)
//	{
//		return gl._price > gr._price;
//	}
//};
//
//bool Func(auto& v1, auto& v2) {
//	return v1 < v2;
//}
//
//int main()
//{
//	vector<Goods> v = { { "苹果", 2.1, 5 },{ "香蕉", 3, 4 },{ "橙子", 2.2, 3 },{ "菠萝", 1.5, 4 } };
//
//	//sort(v.begin(), v.end(), [](const Goods& gl, const Goods& gr) -> bool {return gl._price < gr._price;});
//	//sort(v.begin(), v.end(), [](const Goods& gl, const Goods& gr) -> bool {return gl._price > gr._price;});
//	//sort(v.begin(), v.end(), [](const Goods& gl, const Goods& gr) -> bool {return gl._evaluate < gr._evaluate;});
//	sort(v.begin(), v.end(), [](const Goods& gl, const Goods& gr) -> bool {return gl._evaluate > gr._evaluate;});
//
//	for (auto& e : v) {
//		cout << e._name << ":" << e._price << ":" << e._evaluate << endl;
// 	}
//	cout << endl;
//	return 0;
//}

int main() {
	short c = 65535;
	cout << c << endl;
	//short d{ 65535 };
	//cout << d << endl;s
}
