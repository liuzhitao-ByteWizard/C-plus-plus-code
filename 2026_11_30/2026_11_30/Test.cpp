#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <list>
#include <string>

using namespace std;

//void Test_string2() {
//    int x1 = 1;
//
//    // 将整数 1 转换为字符串 "1"。
//    string x = to_string(x1);
//
//    // 输出 x 的类型名称，具体显示形式取决于编译器。
//    cout << typeid(x).name() << endl;
//
//    string x2("1234");
//
//    // 将字符串 "1234" 转换为 int 类型的整数 1234。
//    int X2 = stoi(x2);
//    cout << typeid(X2).name() << endl;
//
//    string x3("4567");
//
//    // 将字符串 "4567" 转换为 float 类型的浮点数 4567.0。
//    float X3 = stof(x3);
//    cout << typeid(X3).name() << endl;
//}

//int main() {
//    int n; cin >> n;
//    int x = 0;
//    vector<int> v;
//    v.push_back(0);
//    int cnt = n;
//    while (cnt--) {
//        cin >> x;
//        v.push_back(x);
//    }
//    int h = 0;
//    cin >> h;
//    list<int> lt;
//    cnt = n;
//    int cur = 0; //遍历vector
//    while (cnt--) {
//        lt.push_back(h);
//        h = v[h];
//    }
//    for (auto& e : lt) {
//        cout << e << " ";
//    }
//    cout << endl;
//    return 0;
//}

int main() {
	list<int> lt;
	lt.push_back(1); //初始状态
	int q; cin >> q;
	while (q--) {
		auto it = lt.begin();
		int x; cin >> x;
		if (x == 1) {
			int a = 0, b = 0;
			cin >> a >> b;
			while (it != lt.end()) {
				if (*it == a) {
					++it;
					//在it之前插入b
					lt.insert(it, b);
					break;
				}
				++it;
			}
		}
		else if (x == 2) {
			int a; cin >> a;
			it = lt.begin();
			while (it != lt.end()) {
				if (*it == a) {
					++it;
					if (it == lt.end()) {
						cout << "0" << endl;
						break;
					}
					else {
						cout << *it << endl;
						break;
					}
				}
				++it;
			}
		}
		else if(x == 3){
			int a; cin >> a;
			it = lt.begin();
			while (it != lt.end()) {
				if (*it == a) {
					++it;
					lt.erase(it);
					break;
				}
				++it;
			}
		}
	}
	return 0;
}





