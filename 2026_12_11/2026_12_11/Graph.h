#pragma once
// 邻接矩阵
namespace Matrix
{
	//T：顶点的数据类型 ， W是权值的数据类型，默认是无向图、
	//我们默认对应类型的边没有关系时时该类型的最大值或者是最小值
	template<class V, class W, W MAX_W = INT_MAX, bool Direction = false>
	class Graph
	{
	public:
		Graph(const V* vertexs, size_t n)
		{
			// 1. 预留 n 个顶点的容量避免反复扩容，再依次存入顶点并建立“顶点 -> 下标”的映射
			_vertexs.reserve(n);
			for (size_t i = 0; i < n; ++i)
			{
				_vertexs.push_back(vertexs[i]); // 尾插存入顶点，下标 i 即为该顶点的编号
				_vIndexMap[vertexs[i]] = i;     // 记录顶点对应的下标，方便后续快速定位
			}

			// 2. 初始化 n × n 的邻接矩阵，默认全部填为 MAX_W（表示初始时顶点间均无边相连）
			_matrix.resize(n);
			for (size_t i = 0; i < n; ++i)
				_matrix[i].resize(n, MAX_W);
		}

		//获取顶点对应的下标
		size_t GetVertexIndex(const V& v)
		{
			auto ret = _vIndexMap.find(v);
			if (ret != _vIndexMap.end())
			{
				return ret->second;
			}
			else
			{
				//运行时检查的
				//建议不要使用assert断言

				throw invalid_argument("不存在的顶点");
				//防止编译器的检查
				return -1;
			}
		}

		//添加边
		void AddEdge(const V& src , const V& dst , const W& w)
		{
			size_t srci = GetVertexIndex(src);
			size_t dsti = GetVertexIndex(dst);

			// 2. 记录 src -> dst 的边权值（有向图和无向图都需要执行这一步）
			_matrix[srci][dsti] = w;

			// 3. 若为无向图，边是双向对称的，需同步记录 dst -> src 的边权值
			if (Direction == false)
			{
				_matrix[dsti][srci] = w;
			}

		}

		//广度优先遍历
		//void BFS(const V& src)
		//{
		//	//我们需要知道起点
		//	int srci = GetVertexIndex(src);
		//
		//	// 队列和标记数组
		//	queue<int> q;
		//	vector<bool> visited(_vertexs.size(), false); //初始化
		//
		//	q.push(srci);
		//	visited[srci] = true; //入队就标记
		//
		//	while (!q.empty())
		//	{
		//		int front = q.front();
		//		cout << front << ":" << _vertexs[front] << " ";
		//		q.pop();
		//		size_t n = _vertexs.size();
		//		for (size_t i = 0; i < n; i++)
		//		{
		//			if (_matrix[front][i] != MAX_W)
		//			{
		//				//没有被标记，直接入队
		//				if (visited[i] == false)
		//				{
		//					q.push(i);
		//					visited[i] = true;
		//				}
		//			}
		//		}
		//		cout << endl;
		//	}
		//
		//	cout << endl;
		//}

		void BFS(const V& src)
		{
			//我们需要知道起点
			int srci = GetVertexIndex(src);

			// 队列和标记数组
			queue<int> q;
			vector<bool> visited(_vertexs.size(), false); //初始化

			q.push(srci);
			visited[srci] = true; //入队就标记

			int levelsize = 1;
			while (!q.empty())
			{
				while (levelsize--)
				{
					int front = q.front();
					cout << front << ":" << _vertexs[front] << " ";
					q.pop();
					size_t n = _vertexs.size();
					for (size_t i = 0; i < n; i++)
					{
						if (_matrix[front][i] != MAX_W)
						{
							//没有被标记，直接入队
							if (visited[i] == false)
							{
								q.push(i);
								visited[i] = true;
							}
						}
					}
				}
				cout << endl;
				levelsize = q.size(); //层序遍历 - 当遍历出该节点时，将下一层的结点个数记录下来就行了。
			}

			cout << endl;
		}

		void _DFS(size_t srci, vector<bool>& visited)
		{
			//类似于先序遍历
			cout << srci << ":" << _vertexs[srci] << endl;
			visited[srci] = true;

			size_t n = _vertexs.size();
			// 找一个srci相邻的没有访问过的点，去往深度遍历
			for (size_t i = 0; i < n;i++)
			{
				if (_matrix[srci][i] != MAX_W && visited[i] == false)
				{
					_DFS(i, visited);
				}
			}
		}

		void DFS(const V& src)
		{
			//我们需要知道起点
			size_t srci = GetVertexIndex(src);
			vector<bool> visited(_vertexs.size(), false); //初始化
			_DFS(srci, visited);
		}

		struct Edge
		{
			int _srci;
			int _dsti;
			W _w;

			Edge(size_t srci, size_t dsti, const W& w)
				:_srci(srci)
				,_dsti(dsti)
				,_w(w)
			{}

			//建立小根堆 - 大的优先级高
			bool operator>(const Edge& eg) const 
			{
				return _w > eg._w;
			}

		};


		void _AddEdge(size_t srci, size_t dsti, const W& w)
		{
			_matrix[srci][dsti] = w;
			// 无向图
			if (Direction == false)
			{
				_matrix[dsti][srci] = w;
			}
		}

		Graph() = default;

		typedef Graph<V, W, INT_MAX, false> Self;
		//权值最小的生成树
		W Kruskal(Self& mintree)
		{
			int n = _vertexs.size(); //需要知道构造出的顶点个数
			mintree._vertexs = _vertexs;
			mintree._vIndexMap = _vIndexMap;
			mintree._matrix.resize(n);
			for (size_t i = 0; i < n; ++i)
			{
				mintree._matrix[i].resize(n, MAX_W);
			}

			//默认priority_queue是大根堆，我们需要自定义比较规则，会自动调用operator()函数
			priority_queue<Edge, vector<Edge>, greater<Edge>> minque;

			//手动添加边
			for (size_t i = 0; i < n; i++)
			{
				for (size_t j = 0; j < n; j++)
				{
					//这里有可能会重复添加边，我们添加一半就行了（对称矩阵）
					if (i < j && _matrix[i][j] != MAX_W)
						minque.push(Edge(i, j, _matrix[i][j]));
				}
			}

			//选出n-1条边
			int size = 0; //判断是否生成了最小生成树：边的条数
			W totalW = W(); //计算权值
			UnionFindSet ufs(n); //构造出n个结点的集合
			while (!minque.empty())
			{
				Edge min = minque.top();
				minque.pop();
				if (!ufs.InSet(min._srci, min._dsti))
				{
					//两个顶点没有在同一个集合中（没有成环）
					cout << _vertexs[min._srci] << "->" << _vertexs[min._dsti] << ":" << min._w << endl;
					mintree._AddEdge(min._srci, min._dsti, min._w);
					ufs.Union(min._srci, min._dsti);
					totalW += min._w;
					++size;
				}
				else
				{
					cout << "构成环：";
					cout << _vertexs[min._srci] << "->" << _vertexs[min._dsti] << ":" << min._w << endl;
				}
			}

			if (size == n - 1)
				return totalW;
			else
				return W();
 			

		}

		//我们需要知道生成树，也需要知道起始顶点
		W Prim(Self& minTree, const V& src)
		{
			size_t n = _vertexs.size(); //需要知道构造出的顶点个数
			minTree._vertexs = _vertexs;
			minTree._vIndexMap = _vIndexMap;
			minTree._matrix.resize(n);
			for (size_t i = 0; i < n; ++i)
			{
				minTree._matrix[i].resize(n, MAX_W);
			}

			size_t srci = GetVertexIndex(src); //我们需要知道顶点所对应的下标

			//区分X和Y两个集合
			vector<bool> X(n, false); //表示已经标记过的结点
			vector<bool> Y(n, true); //没有标记过的结点

			//标记顶点
			X[srci] = true;
			Y[srci] = false;

			// 从X->Y集合中连接的边里面选出最小的边
			priority_queue<Edge, vector<Edge>, greater<Edge>> minq;
			for (size_t i = 0; i < n; i++)
			{
				//srci与i之间有边进行相连
				if (_matrix[srci][i] != MAX_W)
					minq.push(Edge(srci, i, _matrix[srci][i]));
			}

			cout << "Prim开始选边" << endl;
			size_t size = 0; //记录选边的条数
			W totalW = W(); //记录路径和
			while (!minq.empty())
			{
				Edge min = minq.top();
				minq.pop();

				//如果最小边在已经在X集合了，就不添加
				if (X[min._dsti])
				{
					cout << "构成环:";
					cout << _vertexs[min._srci] << "->" << _vertexs[min._dsti] << ":" << min._w << endl;
				}
				else
				{
					//添加边
					minTree._AddEdge(min._srci, min._dsti, min._w);
					cout << _vertexs[min._srci] << "->" << _vertexs[min._dsti] << ":" << min._w << endl;
					//更新集合
					X[min._dsti] = true;
					Y[min._dsti] = false;
					++size;
					totalW += min._w;
					if (size == n - 1)
						break;

					//继续添加min._dsti连接出去的所有边
					for (size_t i = 0; i < n; i++)
					{
						//不能重复添加边：必须是没遍历过的
						//这个地方可以使用find，count
						if (_matrix[min._dsti][i] != MAX_W && Y[i])
							minq.push(Edge(min._dsti, i, _matrix[min._dsti][i]));
					}
				}
			}

			if (size == n - 1)
				return totalW;
			else
				return W();
		}

		void Dijkstra(const V& src, vector<W>& dist, vector<int>& pPath)
		{
			//1.找到顶点对应的下标
			size_t srci = GetVertexIndex(src);

			//2.先初始化dist和pPath
			size_t n = _vertexs.size();
			dist.resize(n, MAX_W);
			pPath.resize(n, -1);

			//3.更新srci对应的路径长度
			dist[srci] = 0;
			//注意：这里顶点所对应的父路径不一定是0（起始位置）
			pPath[srci] = srci;

			//已经确定的最小路径的顶点集合
			vector<bool> S(n, false); //不能一开始就把srci置为true，不然的话第一次就选不上去了


			for (size_t j = 0; j < n; j++)
			{
				//要把n个顶点的路径都更新一遍
				int u = 0; //选当前结点向外拓展的最短路径u
				int min = MAX_W;
				for (size_t i = 0; i < n; i++)
				{
					if (dist[i] < min && S[i] == false)
					{
						min = dist[i];
						u = i;
					}
				}

				S[u] = true;

				//松弛操作
				for (size_t v = 0; v < n; v++)
				{
					//找出u结点连接出去的所有边，更新dist和pPath
					//1. 2. 3.
					if (_matrix[u][v] != MAX_W && S[v] == false && dist[u] + _matrix[u][v] < dist[v])
					{
						dist[v] = dist[u] + _matrix[u][v];
						pPath[v] = u;
					}
				}
			}
		}

		bool BellmanFord(const V& src, vector<W>& dist, vector<int>& pPath)
		{
			size_t n = _vertexs.size();
			size_t srci = GetVertexIndex(src);

			// vector<W> dist,记录srci-其他顶点最短路径权值数组
			dist.resize(n, MAX_W);
			pPath.resize(n, -1);

			dist[srci] = W();
			pPath[srci] = srci; //顶点的父路径指向自己

			for (size_t k = 0; k < n; k++)
			{
				bool update = false;
				cout << "更新第:" << k << "轮" << endl;
				for (size_t i = 0; i < n; ++i)
				{
					for (size_t j = 0; j < n; ++j)
					{
						//srci -> j == srci -> i + i -> j 
						if (_matrix[i][j] != MAX_W && dist[i] != MAX_W && _matrix[i][j] + dist[i] < dist[j])
						{
							cout << _vertexs[i] << "->" << _vertexs[j] << ":" << _matrix[i][j] << endl;
							dist[j] = _matrix[i][j] + dist[i];
							//更新父路径
							pPath[j] = i;
							update = true;

						}
					}
				}

				// 如果这个轮次中没有更新出更短路径，那么后续轮次就不需要再走了
				if (update == false)
					break;
			}

			for (size_t i = 0; i < n; ++i)
			{
				for (size_t j = 0; j < n; ++j)
				{
					//srci -> j == srci -> i + i -> j 
					if (_matrix[i][j] != MAX_W && dist[i] != MAX_W && _matrix[i][j] + dist[i] < dist[j])
						//如果能继续更新，就构成负权回路
						return false;
				}
			}
			//遍历所有的边
			return true;
		}

		//需要记录从i->j的最短路径和i->j的前驱数组
		void FloydWarshall(vector<vector<W>>& vvDist, vector<vector<int>>& vvpPath)
		{
			//初始化
			size_t n = _vertexs.size();
			vvDist.resize(n);
			vvpPath.resize(n);

			// 初始化权值和路径矩阵
			for (size_t i = 0; i < n; ++i)
			{
				vvDist[i].resize(n, MAX_W);
				vvpPath[i].resize(n, -1);
			}

			//遍历邻接数组，更新直接相连的边
			for (size_t i = 0; i < n; i++)
			{
				for (size_t j = 0; j < n;j++)
				{
					if (_matrix[i][j] != MAX_W)
					{
						vvDist[i][j] = _matrix[i][j];
						vvpPath[i][j] = i;
					}

					//自己到自己的路径为0
					if (i == j)
						vvDist[i][j] = W();

				}
			}

			// 最短路径的更新i-> {其他顶点} ->j
			for (size_t k = 0; k < n; k++)
			{
				for (size_t i = 0; i < n; i++)
				{
					for (size_t j = 0; j < n;j++)
					{
						// k 作为的中间点尝试去更新i->j的路径
						if (vvDist[i][k] != MAX_W && vvDist[k][j] != MAX_W
							&& vvDist[i][k] + vvDist[k][j] < vvDist[i][j])
						{
							vvDist[i][j] = vvDist[i][k] + vvDist[k][j];

							// 找跟j相连的上一个邻接顶点(k->j)
							// 如果k->j 直接相连，上一个点就k，vvpPath[k][j]存就是k
							// 如果k->j 没有直接相连，k->...->x->j，vvpPath[k][j]存就是x
							vvpPath[i][j] = vvpPath[k][j];
						}
					}
				}

				for (size_t i = 0; i < n; ++i)
				{
					for (size_t j = 0; j < n; ++j)
					{
						if (vvDist[i][j] == MAX_W)
						{
							//cout << "*" << " ";
							printf("%3c", '*');
						}
						else
						{
							//cout << vvDist[i][j] << " ";
							printf("%3d", vvDist[i][j]);
						}
					}
					cout << endl;
				}
				cout << endl;

				for (size_t i = 0; i < n; ++i)
				{
					for (size_t j = 0; j < n; ++j)
					{
						//cout << vvParentPath[i][j] << " ";
						printf("%3d", vvpPath[i][j]);
					}
					cout << endl;
				}
				cout << "=================================" << endl;
			}
		}

		void PrintShortPath(const V& src, vector<W>& dist, vector<int>& pPath)
		{
			size_t srci = GetVertexIndex(src);
			size_t n = _vertexs.size();
			for (size_t i = 0; i < n;i++)
			{
				if (i != srci)
				{
					vector<int> Path;
					//找出结点所对应的最短路径
					size_t parenti = i; //先保存结点的父路径，防止再找父路径中丢失了原节点
					while (parenti != srci)
					{
						Path.push_back(parenti);
						parenti = pPath[parenti];
					}
					//最后将顶点push_back进去
					Path.push_back(srci);

					std::reverse(Path.begin(), Path.end());

					for (auto& index : Path)
						cout << _vertexs[index] << "->";
					cout << "权值:";
					cout << dist[i] << endl;
				}
				
			}
		}

		void Print()
		{
			// 顶点
			for (size_t i = 0; i < _vertexs.size(); ++i)
			{
				cout << "[" << i << "]" << "->" << _vertexs[i] << endl;
			}
			cout << endl;

			// 矩阵
			// 横下标
			cout << "  ";
			for (size_t i = 0; i < _vertexs.size(); ++i)
			{
				//cout << i << " ";
				printf("%4d", i);
			}
			cout << endl;

			for (size_t i = 0; i < _matrix.size(); ++i)
			{
				cout << i << " "; // 竖下标
				for (size_t j = 0; j < _matrix[i].size(); ++j)
				{
					//cout << _matrix[i][j] << " ";
					if (_matrix[i][j] == MAX_W)
					{
						//cout << "* ";
						printf("%4c", '*');
					}
					else
					{
						//cout << _matrix[i][j] << " ";
						printf("%4d", _matrix[i][j]);
					}
				}
				cout << endl;
			}
			cout << endl;
		}

	private:
		vector<V> _vertexs;			 // 下标 -> 顶点
		vector<vector<W>> _matrix;   // 存储边集合的矩阵
		map<V, size_t> _vIndexMap;  //	顶点 -> 下标
	};

	void TestFloydWarShall()
	{
		const char* str = "12345";
		Graph<char, int, INT_MAX, true> g(str, strlen(str));
		g.AddEdge('1', '2', 3);
		g.AddEdge('1', '3', 8);
		g.AddEdge('1', '5', -4);
		g.AddEdge('2', '4', 1);
		g.AddEdge('2', '5', 7);
		g.AddEdge('3', '2', 4);
		g.AddEdge('4', '1', 2);
		g.AddEdge('4', '3', -5);
		g.AddEdge('5', '4', 6);
		vector<vector<int>> vvDist;
		vector<vector<int>> vvParentPath;
		g.FloydWarshall(vvDist, vvParentPath);

		// 打印任意两点之间的最短路径
		for (size_t i = 0; i < strlen(str); ++i)
		{
			g.PrintShortPath(str[i], vvDist[i], vvParentPath[i]);
			cout << endl;
		}
	}

	void TestGraphMinTree()
	{
		const char str[] = "abcdefghi";
		Graph<char, int> g(str, strlen(str));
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

		Graph<char, int> pminTree;
		cout << "Prim:" << g.Prim(pminTree, 'a') << endl;
		cout << endl;

		for (size_t i = 0; i < strlen(str); ++i)
		{
			cout << "Prim:" << g.Prim(pminTree, str[i]) << endl;
		}
	}

	void TestGraphDijkstra()
	{
		//const char* str = "syztx";
		//Graph<char, int, INT_MAX, true> g(str, strlen(str));
		//g.AddEdge('s', 't', 10);
		//g.AddEdge('s', 'y', 5);
		//g.AddEdge('y', 't', 3);
		//g.AddEdge('y', 'x', 9);
		//g.AddEdge('y', 'z', 2);
		//g.AddEdge('z', 's', 7);
		//g.AddEdge('z', 'x', 6);
		//g.AddEdge('t', 'y', 2);
		//g.AddEdge('t', 'x', 1);
		//g.AddEdge('x', 'z', 4);
		//vector<int> dist;
		//vector<int> parentPath;
		//g.Dijkstra('s', dist, parentPath);
		//g.PrintShortPath('s', dist, parentPath);

		// 图中带有负权路径时，贪心策略则失效了。
		// 测试结果可以看到s->t->y之间的最短路径没更新出来
		const char* str = "sytx";
		Graph<char, int, INT_MAX, true> g(str, strlen(str));
		g.AddEdge('s', 't', 10);
		g.AddEdge('s', 'y', 5);
		g.AddEdge('t', 'y', -7);
		g.AddEdge('y', 'x', 3);

		vector<int> dist;
		vector<int> parentPath;
		g.Dijkstra('s', dist, parentPath);
		g.PrintShortPath('s', dist, parentPath);
	}

	void TestGraphBellmanFord()
	{
		//const char* str = "syztx";
		//Graph<char, int, INT_MAX, true> g(str, strlen(str));
		//g.AddEdge('s', 't', 6);
		//g.AddEdge('s', 'y', 7);
		//g.AddEdge('y', 'z', 9);
		//g.AddEdge('y', 'x', -3);
		//g.AddEdge('z', 's', 2);
		//g.AddEdge('z', 'x', 7);
		//g.AddEdge('t', 'x', 5);
		//g.AddEdge('t', 'y', 8);
		//g.AddEdge('t', 'z', -4);
		//g.AddEdge('x', 't', -2);

		//vector<int> dist;
		//vector<int> parentPath;
		//if (g.BellmanFord('s', dist, parentPath))
		//{
		//	g.PrintShortPath('s', dist, parentPath);
		//}
		//else
		//{
		//	cout << "存在负权回路" << endl;
		//}

		// 微调图结构，带有负权回路的测试
		const char* str = "syztx";
		Graph<char, int, INT_MAX, true> g(str, strlen(str));
		g.AddEdge('s', 't', 6);
		g.AddEdge('s', 'y', 7);
		g.AddEdge('y', 'x', -3);
		g.AddEdge('y', 'z', 9);
		g.AddEdge('y', 'x', -3);
		g.AddEdge('y', 's', 1);  // 新增
		g.AddEdge('z', 's', 2);
		g.AddEdge('z', 'x', 7);
		g.AddEdge('t', 'x', 5);
		g.AddEdge('t', 'y', -8); // 更改
		g.AddEdge('t', 'z', -4);
		g.AddEdge('x', 't', -2);

		vector<int> dist;
		vector<int> parentPath;
		if (g.BellmanFord('s', dist, parentPath))
		{
		  g.PrintShortPath('s', dist, parentPath);
		}
		else
		{
		  cout << "存在负权回路" << endl;
		}
	}
}

//邻接表
namespace linktable
{
	//存权值
	template <class W>
	struct Edge
	{
		//数据域-邻接顶点
		//int _srci; 
		int _dsti; //邻接顶点下标
		W _w; //权值
		//指针域
		Edge<W>* _next;

		Edge(int dsti, const W& w)
			:_dsti(dsti)
			, _w(w)
			,_next(nullptr)
		{}


	};

	template<class V, class W, W MAX_W = INT_MAX, bool Direction = false>
	class Graph
	{
	public:
		typedef Edge<W> Edge;
		Graph(const V* vertexs, size_t n)
		{
			_vertexs.reserve(n);
			for (size_t i = 0; i < n; ++i)
			{
				_vertexs.push_back(vertexs[i]); // 尾插存入顶点，下标 i 即为该顶点的编号
				_vIndexMap[vertexs[i]] = i;     // 记录顶点对应的下标，方便后续快速定位
			}
			_tables.resize(n , nullptr);
		}

		//获取顶点对应的下标
		size_t GetVertexIndex(const V& v)
		{
			auto ret = _vIndexMap.find(v);
			if (ret != _vIndexMap.end())
			{
				return ret->second;
			}
			else
			{
				//运行时检查的
				//建议不要使用assert断言
				throw invalid_argument("不存在的顶点");
				//防止编译器的检查
				return -1;
			}
		}

		//添加边
		void AddEdge(const V& src, const V& dst, const W& w)
		{
			int srci = GetVertexIndex(src);
			int dsti = GetVertexIndex(dst);

			Edge* node = new Edge(dsti, w);
			//将dst所对应的下标头插到src中
			node->_next = _tables[srci];
			_tables[srci] = node;
			
			//若为无向图，边是双向对称的，需同步记录 dst -> src 的边权值
			if (Direction == false)
			{
				Edge* node = new Edge(srci, w);
				//将dst所对应的下标头插到src中
				node->_next = _tables[dsti];
				_tables[dsti] = node;
			}

		}

		void Print()
		{
			// 顶点
			for (size_t i = 0; i < _vertexs.size(); ++i)
			{
				cout << "[" << i << "]" << "->" << _vertexs[i] << endl;
			}
			cout << endl;

			for (size_t i = 0; i < _tables.size(); ++i)
			{
				cout << _vertexs[i] << "[" << i << "]->";
				Edge* cur = _tables[i];
				while (cur)
				{
					cout << "[" << _vertexs[cur->_dsti] << ":" << cur->_dsti << ":" << cur->_w << "]->";
					cur = cur->_next;
				}
				cout << "nullptr" << endl;
			}
		}


	private:
		//需要映射顶点与下标之间的对应关系
		vector<V> _vertexs;			 // 下标 -> 顶点
		map<V, size_t> _vIndexMap;  //	顶点 -> 下标
		//邻接表 - 指针数组
		vector<Edge*> _tables;		// 邻接表
	};

}

