#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ====================== 第一步：常量+结构体定义（必须最开头） ======================
#define MAX_NODE 20  // 最大节点数
#define INF 999999   // 无边标记

// 节点结构体
typedef struct {
    char name[10];  // 节点名（如Z、A1）
} Node;

// 邻接矩阵结构体
typedef struct {
    Node nodes[MAX_NODE];    // 节点集合
    int edges[MAX_NODE][MAX_NODE];  // 边权值矩阵
    int node_num;            // 当前节点数
    int edge_num;            // 当前边数
} AdjMatrixGraph;

// 邻接表-边节点
typedef struct EdgeNode {
    int adj_index;           // 邻接节点索引
    int weight;              // 边权值
    struct EdgeNode* next;   // 下一条边
} EdgeNode;

// 邻接表-顶点节点
typedef struct VertexNode {
    Node node;               // 顶点信息
    EdgeNode* first_edge;    // 第一条边
} VertexNode;

// 邻接表整体结构
typedef struct {
    VertexNode adj_list[MAX_NODE];  // 顶点数组
    int node_num;                   // 当前节点数
    int edge_num;                   // 当前边数
} AdjListGraph;

// 全局访问标记（遍历用）
int visited[MAX_NODE] = { 0 };

// ====================== 第二步：函数声明 ======================
// 邻接矩阵操作
void InitAdjMatrix(AdjMatrixGraph* G);
int AddNodeToMatrix(AdjMatrixGraph* G, const char* node_name);
void AddEdgeToMatrix(AdjMatrixGraph* G, int from, int to, int weight, int is_undirected);
void DelNodeFromMatrix(AdjMatrixGraph* G, int del_index);
int FindNodeInMatrix(AdjMatrixGraph* G, const char* node_name);
void PrintAdjMatrix(AdjMatrixGraph* G);

// 邻接表操作
void InitAdjList(AdjListGraph* G);
int AddNodeToList(AdjListGraph* G, const char* node_name);
void AddEdgeToList(AdjListGraph* G, int from, int to, int weight, int is_undirected);
void PrintAdjList(AdjListGraph* G);

// 遍历操作
void DFS_Matrix(AdjMatrixGraph* G, int start);
void BFS_Matrix(AdjMatrixGraph* G, int start);

// ====================== 第三步：函数实现 ======================
// 初始化邻接矩阵
void InitAdjMatrix(AdjMatrixGraph* G) {
    G->node_num = 0;
    G->edge_num = 0;
    for (int i = 0; i < MAX_NODE; i++) {
        for (int j = 0; j < MAX_NODE; j++) {
            G->edges[i][j] = INF;
        }
    }
}

// 添加节点到邻接矩阵
int AddNodeToMatrix(AdjMatrixGraph* G, const char* node_name) {
    if (G->node_num >= MAX_NODE) {
        printf("节点数达到上限！\n");
        return -1;
    }
    // 检查重复节点
    for (int i = 0; i < G->node_num; i++) {
        if (strcmp(G->nodes[i].name, node_name) == 0) {
            printf("节点%s已存在！\n", node_name);
            return -1;
        }
    }
    strcpy(G->nodes[G->node_num].name, node_name);
    G->node_num++;
    printf("添加节点%s成功！\n", node_name);
    return G->node_num - 1;
}

// 添加带权边到邻接矩阵
void AddEdgeToMatrix(AdjMatrixGraph* G, int from, int to, int weight, int is_undirected) {
    if (from < 0 || from >= G->node_num || to < 0 || to >= G->node_num) {
        printf("节点索引无效！\n");
        return;
    }
    G->edges[from][to] = weight;
    if (is_undirected) {  // 无向图：双向赋值
        G->edges[to][from] = weight;
    }
    G->edge_num++;
    printf("添加边%s->%s(权值%d)成功！\n", G->nodes[from].name, G->nodes[to].name, weight);
}

// 删除邻接矩阵节点
void DelNodeFromMatrix(AdjMatrixGraph* G, int del_index) {
    if (del_index < 0 || del_index >= G->node_num) {
        printf("节点索引无效！\n");
        return;
    }
    // 行/列前移
    for (int i = del_index; i < G->node_num - 1; i++) {
        for (int j = 0; j < G->node_num; j++) {
            G->edges[i][j] = G->edges[i + 1][j];
            G->edges[j][i] = G->edges[j][i + 1];
        }
        strcpy(G->nodes[i].name, G->nodes[i + 1].name);
    }
    // 清空最后一行/列
    for (int j = 0; j < G->node_num; j++) {
        G->edges[G->node_num - 1][j] = INF;
        G->edges[j][G->node_num - 1] = INF;
    }
    memset(&G->nodes[G->node_num - 1], 0, sizeof(Node));
    G->node_num--;
    printf("删除节点成功！\n");
}

// 查找邻接矩阵节点
int FindNodeInMatrix(AdjMatrixGraph* G, const char* node_name) {
    for (int i = 0; i < G->node_num; i++) {
        if (strcmp(G->nodes[i].name, node_name) == 0) {
            return i;
        }
    }
    return -1;
}

// 打印邻接矩阵
void PrintAdjMatrix(AdjMatrixGraph* G) {
    printf("\n========== 邻接矩阵 ==========\n");
    printf("    ");
    for (int i = 0; i < G->node_num; i++) {
        printf("%-6s", G->nodes[i].name);
    }
    printf("\n");
    for (int i = 0; i < G->node_num; i++) {
        printf("%-4s", G->nodes[i].name);
        for (int j = 0; j < G->node_num; j++) {
            if (G->edges[i][j] == INF) {
                printf("%-6s", "∞");
            }
            else {
                printf("%-6d", G->edges[i][j]);
            }
        }
        printf("\n");
    }
    printf("==============================\n");
}

// 初始化邻接表
void InitAdjList(AdjListGraph* G) {
    G->node_num = 0;
    G->edge_num = 0;
    for (int i = 0; i < MAX_NODE; i++) {
        G->adj_list[i].first_edge = NULL;
    }
}

// 添加节点到邻接表
int AddNodeToList(AdjListGraph* G, const char* node_name) {
    if (G->node_num >= MAX_NODE) {
        printf("节点数达到上限！\n");
        return -1;
    }
    for (int i = 0; i < G->node_num; i++) {
        if (strcmp(G->adj_list[i].node.name, node_name) == 0) {
            printf("节点%s已存在！\n", node_name);
            return -1;
        }
    }
    strcpy(G->adj_list[G->node_num].node.name, node_name);
    G->adj_list[G->node_num].first_edge = NULL;
    G->node_num++;
    printf("添加节点%s成功！\n", node_name);
    return G->node_num - 1;
}

// 添加带权边到邻接表
void AddEdgeToList(AdjListGraph* G, int from, int to, int weight, int is_undirected) {
    if (from < 0 || from >= G->node_num || to < 0 || to >= G->node_num) {
        printf("节点索引无效！\n");
        return;
    }
    // 正向边
    EdgeNode* new_edge = (EdgeNode*)malloc(sizeof(EdgeNode));
    new_edge->adj_index = to;
    new_edge->weight = weight;
    new_edge->next = G->adj_list[from].first_edge;
    G->adj_list[from].first_edge = new_edge;
    G->edge_num++;
    printf("添加边%s->%s(权值%d)成功！\n", G->adj_list[from].node.name, G->adj_list[to].node.name, weight);

    // 无向图：反向边
    if (is_undirected) {
        EdgeNode* new_edge2 = (EdgeNode*)malloc(sizeof(EdgeNode));
        new_edge2->adj_index = from;
        new_edge2->weight = weight;
        new_edge2->next = G->adj_list[to].first_edge;
        G->adj_list[to].first_edge = new_edge2;
        G->edge_num++;
    }
}

// 打印邻接表
void PrintAdjList(AdjListGraph* G) {
    printf("\n========== 邻接表 ==========\n");
    for (int i = 0; i < G->node_num; i++) {
        printf("%s -> ", G->adj_list[i].node.name);
        EdgeNode* p = G->adj_list[i].first_edge;
        while (p != NULL) {
            printf("%s(%d) -> ", G->adj_list[p->adj_index].node.name, p->weight);
            p = p->next;
        }
        printf("NULL\n");
    }
    printf("============================\n");
}

// DFS遍历（邻接矩阵）
void DFS_Matrix(AdjMatrixGraph* G, int start) {
    printf("%s ", G->nodes[start].name);
    visited[start] = 1;
    for (int i = 0; i < G->node_num; i++) {
        if (G->edges[start][i] != INF && !visited[i]) {
            DFS_Matrix(G, i);
        }
    }
}

// BFS遍历（邻接矩阵）
void BFS_Matrix(AdjMatrixGraph* G, int start) {
    int queue[MAX_NODE], front = 0, rear = 0;
    memset(visited, 0, sizeof(visited));

    printf("%s ", G->nodes[start].name);
    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        int curr = queue[front++];
        for (int i = 0; i < G->node_num; i++) {
            if (G->edges[curr][i] != INF && !visited[i]) {
                printf("%s ", G->nodes[i].name);
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
}

// ====================== 第四步：主函数（测试） ======================
int main() {
    // 1. 测试带权无向图（邻接矩阵）
    AdjMatrixGraph undir_graph;
    InitAdjMatrix(&undir_graph);

    // 添加8个节点（ZHANGSAN拆分）
    int z = AddNodeToMatrix(&undir_graph, "Z");
    int h = AddNodeToMatrix(&undir_graph, "H");
    int a1 = AddNodeToMatrix(&undir_graph, "A1");
    int n1 = AddNodeToMatrix(&undir_graph, "N1");
    int g = AddNodeToMatrix(&undir_graph, "G");
    int s = AddNodeToMatrix(&undir_graph, "S");
    int a2 = AddNodeToMatrix(&undir_graph, "A2");
    int n2 = AddNodeToMatrix(&undir_graph, "N2");

    // 添加带权边
    AddEdgeToMatrix(&undir_graph, z, h, 2, 1);
    AddEdgeToMatrix(&undir_graph, h, a1, 5, 1);
    AddEdgeToMatrix(&undir_graph, a1, n1, 3, 1);
    AddEdgeToMatrix(&undir_graph, n1, g, 1, 1);
    AddEdgeToMatrix(&undir_graph, g, s, 4, 1);
    AddEdgeToMatrix(&undir_graph, s, a2, 6, 1);
    AddEdgeToMatrix(&undir_graph, a2, n2, 2, 1);
    AddEdgeToMatrix(&undir_graph, n2, z, 3, 1);

    // 打印邻接矩阵
    PrintAdjMatrix(&undir_graph);

    // 查找节点
    int find_idx = FindNodeInMatrix(&undir_graph, "S");
    printf("\n查找节点S的索引：%d\n", find_idx);

    // 删除节点A1
    DelNodeFromMatrix(&undir_graph, a1);
    PrintAdjMatrix(&undir_graph);

    // DFS/BFS遍历
    memset(visited, 0, sizeof(visited));
    printf("\nDFS遍历（从Z开始）：");
    DFS_Matrix(&undir_graph, z);
    printf("\nBFS遍历（从Z开始）：");
    BFS_Matrix(&undir_graph, z);

    // 2. 测试带权有向图（邻接表）
    AdjListGraph dir_graph;
    InitAdjList(&dir_graph);
    AddNodeToList(&dir_graph, "Z");
    AddNodeToList(&dir_graph, "H");
    AddNodeToList(&dir_graph, "A1");
    AddNodeToList(&dir_graph, "N1");
    AddNodeToList(&dir_graph, "G");
    AddNodeToList(&dir_graph, "S");
    AddNodeToList(&dir_graph, "A2");
    AddNodeToList(&dir_graph, "N2");
    AddEdgeToList(&dir_graph, 0, 1, 2, 0);  // Z→H(2)
    AddEdgeToList(&dir_graph, 1, 2, 5, 0);  // H→A1(5)
    PrintAdjList(&dir_graph);

    system("pause");  // 防止控制台闪退
    return 0;
}
