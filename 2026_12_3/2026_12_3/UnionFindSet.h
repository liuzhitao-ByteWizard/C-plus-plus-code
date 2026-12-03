#pragma once

// 并查集（基于父指针数组实现）
class UnionFindSet
{
public:
    // 构造函数：初始化 size 个元素并全部置为 -1
    // 初始时每个元素都是根节点，各自独立成一个大小为 1 的集合
    UnionFindSet(int size)
        : _set(size, -1)
    {
    }

    // 查找元素 x 所在集合的根节点下标
    size_t FindRoot(int x)
    {
        // 值为非负数说明存的是父节点下标，持续向上追溯直到遇到负数（根节点）
        while (_set[x] >= 0)
            x = _set[x];

        return x;
    }

    // 合并元素 x1 和 x2 所在的两个集合
    void Union(int x1, int x2)
    {
        // 先分别找到两个元素所在集合的根节点
        int root1 = FindRoot(x1);
        int root2 = FindRoot(x2);

        // 只有两个元素不在同一个集合中时，才需要合并
        if (root1 != root2)
        {
            _set[root1] += _set[root2]; // 将 root2 集合的元素个数累加到 root1（均为负数）
            _set[root2] = root1;        // 让 root2 指向 root1，并入 root1 所在的集合
        }
    }

    // 统计当前并查集中独立集合的个数
    size_t SetCount()
    {
        size_t count = 0;
        // 遍历数组，负值的个数即根节点的个数，也就是集合的总数
        for (size_t i = 0; i < _set.size(); ++i)
        {
            if (_set[i] < 0)
                count++;
        }

        return count;
    }

private:
    // 下标即元素编号；非负值存父节点下标，负值表示根节点且绝对值为该集合元素个数
    std::vector<int> _set;
};
