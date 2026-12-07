#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <map>
#include <queue>

using namespace std;

#include "UnionFindSet.h"
#include "Graph.h"

//void TestUnionFindSet()
//{
//	UnionFindSet ufs(10);
//	ufs.Union(8, 9);
//	ufs.Union(7, 8);
//	ufs.Union(6, 7);
//	ufs.Union(5, 6);
//	ufs.Union(4, 5);
//
//	ufs.FindRoot(6);
//	ufs.FindRoot(9);
//}

//// 测试有向带权图（邻接矩阵版）的构造、添边与打印
//void TestGraph()
//{
//    // 创建有向图：顶点类型为 char，权值类型为 int，无边标记为 INT_MAX，Direction = true（有向图）
//    // 传入字符串 "0123" 作为 4 个顶点：'0'、'1'、'2'、'3'
//    Matrix::Graph<char, int, INT_MAX, true> g("0123", 4);
//
//    // 添加有向边：AddEdge(起点, 终点, 权值)
//    g.AddEdge('0', '1', 1);
//    g.AddEdge('0', '3', 4);
//    g.AddEdge('1', '3', 2);
//    g.AddEdge('1', '2', 9);
//    g.AddEdge('2', '3', 8);
//    g.AddEdge('2', '1', 5);
//    g.AddEdge('2', '0', 3);
//    g.AddEdge('3', '2', 6);
//    // 打印图的顶点映射、邻接矩阵及边信息
//    //g.Print();
//}

//void TestBDFS()
//{
//	string a[] = { "张三", "李四", "王五", "赵六", "周七" };
//	Matrix::Graph<string, int> g1(a, sizeof(a) / sizeof(string));
//	g1.AddEdge("张三", "李四", 100);
//	g1.AddEdge("张三", "王五", 200);
//	g1.AddEdge("王五", "赵六", 30);
//	g1.AddEdge("王五", "周七", 30);
//	g1.Print();
//
//	g1.BFS("张三");
//	g1.DFS("张三");
//}

//void TestGraph()
//{
//	string a[] = { "张三", "李四", "王五", "赵六" };
//	linktable::Graph<string, int> g1(a, 4); //无向图
//	//linktable::Graph<string, int , INT_MAX, true> g2(a, 4); //有向图
//	//添加src到dst上面的边
//	g1.AddEdge("张三", "李四", 100);
//	g1.AddEdge("张三", "王五", 200);
//	g1.AddEdge("王五", "赵六", 30);
//	g1.Print();
//}

void TestGraphMinTree()
{
    const char* str = "abcdefghi";
    Matrix::Graph<char, int> g(str, strlen(str));
    g.AddEdge('a', 'b', 4);
    g.AddEdge('a', 'h', 8);
    //g.AddEdge('a', 'h', 9);
    g.AddEdge('b', 'c', 8);
    g.AddEdge('b', 'h', 11);
    g.AddEdge('c', 'i', 2);
    g.AddEdge('c', 'f', 4);
    g.AddEdge('c', 'd', 7);
    g.AddEdge('d', 'f', 14);
    g.AddEdge('d', 'e', 9);
    g.AddEdge('e', 'f', 10);
    g.AddEdge('f', 'g', 2);
    g.AddEdge('g', 'h', 1);
    g.AddEdge('g', 'i', 6);
    g.AddEdge('h', 'i', 7);

    Matrix::Graph<char, int> kminTree;
    cout << "Kruskal:" << g.Kruskal(kminTree) << endl;
    kminTree.Print();

    //Matrix::Graph<char, int> pminTree;
    //cout << "Prim:" << g.Prim(pminTree, 'a') << endl;
    //pminTree.Print();
}

int main()
{
	//TestUnionFindSet();
	//TestBDFS();
    TestGraphMinTree();
	return 0;
}
