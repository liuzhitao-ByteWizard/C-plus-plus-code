#pragma once
// 临接矩阵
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
			int srci = GetVertexIndex(src);
			int dsti = GetVertexIndex(dst);

			// 2. 记录 src -> dst 的边权值（有向图和无向图都需要执行这一步）
			_matrix[srci][dsti] = w;

			// 3. 若为无向图，边是双向对称的，需同步记录 dst -> src 的边权值
			if (Direction == false)
			{
				_matrix[dsti][srci] = w;
			}

		}

		void Print()
		{
			// 打印顶点和下标映射关系
			for (size_t i = 0; i < _vertexs.size(); ++i)
			{
				cout << _vertexs[i] << "-" << i << " ";
			}
			cout << endl << endl;

			cout << "  ";
			for (size_t i = 0; i < _vertexs.size(); ++i)
			{
				cout << i << " ";
			}
			cout << endl;

			// 打印矩阵
			for (size_t i = 0; i < _matrix.size(); ++i)
			{
				cout << i << " ";
				for (size_t j = 0; j < _matrix[i].size(); ++j)
				{
					if (_matrix[i][j] != MAX_W)
						cout << _matrix[i][j] << " ";
					else
						cout << "#" << " ";
				}
				cout << endl;
			}
			cout << endl << endl;

			// 打印所有的边
			for (size_t i = 0; i < _matrix.size(); ++i)
			{
				for (size_t j = 0; j < _matrix[i].size(); ++j)
				{
					if (i < j && _matrix[i][j] != MAX_W)
					{
						cout << _vertexs[i] << "-" << _vertexs[j] << ":" << _matrix[i][j] << endl;
					}
				}
			}
		}

	private:
		vector<V> _vertexs;			 // 下标 -> 顶点
		vector<vector<W>> _matrix;   // 存储边集合的矩阵
		map<V, size_t> _vIndexMap;  //	顶点 -> 下标
	};

}

