#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <map>

using namespace std;

#include "UnionFindSet.h" //这个要在展开命名空间std下面写
#include "Graph.h"

//void TestUFS()
//{
//	UnionFindSet u(10);
//
//	u.Union(0, 6);
//	u.Union(7, 6);
//	u.Union(7, 8);
//
//	u.Union(1, 4);
//	u.Union(4, 9);
//
//	u.Union(2, 3);
//	u.Union(2, 5);
//
//	cout << u.SetCount() << endl;
//}
//
//int main() 
//{
//	TestUFS();
//	return 0;
//
// }

void TestGraph()
{
	Matrix::Graph<char, int, INT_MAX, true> g("0123", 4);
	g.AddEdge('0', '1', 1);
	g.AddEdge('0', '3', 4);
	g.AddEdge('1', '3', 2);
	g.AddEdge('1', '2', 9);
	g.AddEdge('2', '3', 8);
	g.AddEdge('2', '1', 5);
	g.AddEdge('2', '0', 3);
	g.AddEdge('3', '2', 6);

	g.Print();
}

int main()
{
	TestGraph();
	return 0;
}
