#pragma once
#include <functional>

namespace byte {
	template <class T>
	class shared_ptr {
	public:
		explicit shared_ptr(T* ptr)
			:_ptr(ptr)
			, _pcount(new int(1)) {
		}

		template <class D>
		shared_ptr(T* ptr , D del)
			:_ptr(ptr)
			,_pcount(new int(1))
			,_del(del){}

		shared_ptr(const shared_ptr<T>& sp)
			:_ptr(sp._ptr)
			, _pcount(sp._pcount)
			,_del(sp._del){
			(*_pcount)++;
		}

		~shared_ptr() {
			Release();
		}

		void Release() {
			if (_pcount && --(*_pcount) == 0) {
				_del(_ptr); //进行对应的回调
				delete _pcount;
				_ptr = nullptr;
				_pcount = nullptr;
			}
		}

		shared_ptr<T>& operator=(const shared_ptr<T>& sp) {
			//不能自己给自己赋值
			if (this != &sp) {
				//判断被赋值对象的引用计数是否为1
				Release();
				_ptr = sp._ptr;
				_pcount = sp._pcount;
				_del = sp._del;
				++(*_pcount);
			}
			return *this;
		}

		//面试不建议写移动构造和移动复制
		shared_ptr(shared_ptr&& sp) 
		:_ptr(sp._ptr)
		,_pcount(sp._pcount)
		,_del(_del){
			sp._ptr = nullptr;
			sp._pcount = nullptr;
		}

		// 移动赋值：防止自移动，先释放当前旧资源，再接管右值对象的资源并将其置空
		shared_ptr<T>& operator=(shared_ptr<T>&& sp) noexcept {
			if (this != &sp) {
				Release();
				_ptr = sp._ptr;
				_pcount = sp._pcount;
				_del = sp._del;
				sp._ptr = nullptr;
				sp._pcount = nullptr;
			}
			return *this;
		}

		T& operator*()
		{
			return *_ptr;
		}

		T* operator->()
		{
			return _ptr;
		}

		T* get() const {
			return _ptr;
		}

		int use_count() const
		{
			return *_pcount;
		}
	private:
		T* _ptr;
		int* _pcount;
		function<void(T*)> _del = [](T* ptr) {delete ptr;};
	};
}

