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

