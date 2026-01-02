#include <stdio.h>
#include <limits.h>

// 1. 先定义节点数量N（必须在函数之前）
#define N 7
// 节点名称映射
char nodes[] = {'D', 'U', 'X', 'I', 'A', 'O', 'L'};
// 图的邻接矩阵
int graph[N][N] = {
    {0, 2, INT_MAX, INT_MAX, INT_MAX, 3, 3},    // D(0)
    {2, 0, 4, INT_MAX, INT_MAX, INT_MAX, INT_MAX}, // U(1)
    {INT_MAX, 4, 0, 2, INT_MAX, INT_MAX, INT_MAX}, // X(2)
    {INT_MAX, INT_MAX, 2, 0, 2, 2, INT_MAX},       // I(3)
    {INT_MAX, INT_MAX, INT_MAX, 2, 0, 1, INT_MAX}, // A(4)
    {3, INT_MAX, INT_MAX, 2, 1, 0, 2},             // O(5)
    {3, INT_MAX, INT_MAX, INT_MAX, INT_MAX, 2, 0}  // L(6)
};

// 2. 再定义prim函数
void prim(int start) {
    int selected[N];    // 标记节点是否已加入最小生成树
    int min_weight[N];  // 存储每个节点到生成树的最小权值
    int parent[N];      // 存储最小生成树中节点的父节点
    int total_weight = 0; // 最小生成树总权值

    // 初始化
    for (int i = 0; i < N; i++) {
        selected[i] = 0;
        min_weight[i] = graph[start][i];
        parent[i] = (min_weight[i] != INT_MAX) ? start : -1;
    }
    selected[start] = 1; // 起点加入生成树
    min_weight[start] = 0;
    parent[start] = -1;

    // 选择N-1条边
    for (int i = 1; i < N; i++) {
        int min_val = INT_MAX;
        int u = -1;

        // 寻找未加入生成树且权值最小的节点u
        for (int j = 0; j < N; j++) {
            if (!selected[j] && min_weight[j] < min_val) {
                min_val = min_weight[j];
                u = j;
            }
        }

        if (u == -1) {
            printf("图不连通，无法构建最小生成树！\n");
            return;
        }

        // 将u加入生成树
        selected[u] = 1;
        total_weight += min_val;
        printf("边：%c - %c，权值：%d\n", nodes[parent[u]], nodes[u], min_val);

        // 更新未加入生成树的节点的最小权值
        for (int v = 0; v < N; v++) {
            if (!selected[v] && graph[u][v] != INT_MAX && graph[u][v] < min_weight[v]) {
                min_weight[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    printf("最小生成树总权值：%d\n", total_weight);
}

// 主函数（测试）
int main() {
    prim(0); // 以D(0)为起点
    return 0;
}
