#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 常量定义
#define MAX_NODE 20  // 最大节点数（≥8）
#define INF 999999   // 表示无边（权值无穷大）

// 节点结构体（存储节点名称）
typedef struct {
    char name[10];  // 节点名（处理重复字母：A1、A2）
} Node;

// 邻接矩阵结构体
typedef struct {
    Node nodes[MAX_NODE];    // 节点集合
    int edges[MAX_NODE][MAX_NODE];  // 边的权值
    int node_num;            // 当前节点数
    int edge_num;            // 当前边数
} AdjMatrixGraph;

// 邻接表：边的节点结构体
typedef struct EdgeNode {
    int adj_index;           // 邻接节点的索引
    int weight;              // 边的权值
    struct EdgeNode *next;   // 下一条边
} EdgeNode;

// 邻接表：顶点结构体
typedef struct VertexNode {
    Node node;               // 顶点信息
    EdgeNode *first_edge;    // 第一条边
} VertexNode;

// 邻接表整体结构
typedef struct {
    VertexNode adj_list[MAX_NODE];  // 顶点数组
    int node_num;                   // 当前节点数
    int edge_num;                   // 当前边数
} AdjListGraph;

// 全局访问标记（遍历用）
int visited[MAX_NODE] = {0};

// ************************** 邻接矩阵操作 **************************
// 1. 初始化邻接矩阵图
void InitAdjMatrix(AdjMatrixGraph *G) {
    G->node_num = 0;
    G->edge_num = 0;
    // 初始化边为无边（INF）
    for (int i = 0; i < MAX_NODE; i++) {
        for (int j = 0; j < MAX_NODE; j++) {
            G->edges[i][j] = INF;
        }
    }
}

// 2. 添加节点到邻接矩阵（适配VS编译器，参数加const）
int AddNodeToMatrix(AdjMatrixGraph *G, const char *node_name) {
    if (G->node_num >= MAX_NODE) {
        printf("节点数达到上限！\n");
        return -1;
    }
    // 检查节点是否已存在
    for (int i = 0; i < G->node_num; i++) {
        if (strcmp(G->nodes[i].name, node_name) == 0) {
            printf("节点%s已存在！\n", node_name);
            return -1;
        }
    }
    // 添加新节点
    strcpy(G->nodes[G->node_num].name, node_name);
    G->node_num++;
    printf("添加节点%s成功！\n", node_name);
    return G->node_num - 1;  // 返回新节点的索引
}

// 3. 添加带权边到邻接矩阵（无向图：双向赋值；有向图：单向赋值）
void AddEdgeToMatrix(AdjMatrixGraph *G, int from, int to, int weight, int is_undirected) {
    if (from < 0 || from >= G->node_num || to < 0 || to >= G->node_num) {
        printf("节点索引无效！\n");
        return;
    }
    G->edges[from][to] = weight;
    if (is_undirected) {  // 无向图，双向边
        G->edges[to][from] = weight;
    }
    G->edge_num++;
    printf("添加边%s->%s(权值%d)成功！\n", G->nodes[from].name, G->nodes[to].name, weight);
}

// 4. 删除节点（邻接矩阵）
void DelNodeFromMatrix(AdjMatrixGraph *G, int del_index) {
    if (del_index < 0 || del_index >= G->node_num) {
        printf("节点索引无效！\n");
        return;
    }
    // 1. 删除节点对应的行和列（后面的行/列前移）
    for (int i = del_index; i < G->node_num - 1; i++) {
        // 行前移
        for (int j = 0; j < G->node_num; j++) {
            G->edges[i][j] = G->edges[i+1][j];
        }
        // 列前移
        for (int j = 0; j < G->node_num; j++) {
            G->edges[j][i] = G->edges[j][i+1];
        }
        // 节点信息前移
        strcpy(G->nodes[i].name, G->nodes[i+1].name);
    }
    // 2. 清空最后一行/列和节点
    for (int j = 0; j < G->node_num; j++) {
        G->edges[G->node_num-1][j] = INF;
        G->edges[j][G->node_num-1] = INF;
    }
    memset(&G->nodes[G->node_num-1], 0, sizeof(Node));
    G->node_num--;
    printf("删除节点成功！\n");
}

// 5. 查找节点（返回索引，-1表示不存在）
int FindNodeInMatrix(AdjMatrixGraph *G, const char *node_name) {
    for (int i = 0; i < G->node_num; i++) {
        if (strcmp(G->nodes[i].name, node_name) == 0) {
            return i;
        }
    }
    return -1;
}

// 6. 打印邻接矩阵（方便截图）
void PrintAdjMatrix(AdjMatrixGraph *G) {
    printf("\n========== 邻接矩阵 ==========\n");
    // 打印节点名（表头）
    printf("    ");
    for (int i = 0; i < G->node_num; i++) {
        printf("%-6s", G->nodes[i].name);
    }
    printf("\n");
    // 打印矩阵内容
    for (int i = 0; i < G->node_num; i++) {
        printf("%-4s", G->nodes[i].name);
        for (int j = 0; j < G->node_num; j++) {
            if (G->edges[i][j] == INF) {
                printf("%-6s", "∞");
            } else {
                printf("%-6d", G->edges[i][j]);
            }
        }
        printf("\n");
    }
    printf("==============================\n");
}

// ************************** 邻接表操作 **************************
// 1. 初始化邻接表
void InitAdjList(AdjListGraph *G) {
    G->node_num = 0;
    G->edge_num = 0;
    for (int i = 0; i < MAX_NODE; i++) {
        G->adj_list[i].first_edge = NULL;
    }
}

// 2. 添加节点到邻接表（适配VS编译器，参数加const）
int AddNodeToList(AdjListGraph *G, const char *node_name) {
    if (G->node_num >= MAX_NODE) {
        printf("节点数达到上限！\n");
        return -1;
    }
    // 检查重复
    for (int i = 0; i < G->node_num; i++) {
        if (strcmp(G->adj_list[i].node.name, node_name) == 0) {
            printf("节点%s已存在！\n", node_name);
            return -1;
        }
    }
    // 添加新节点
    strcpy(G->adj_list[G->node_num].node.name, node_name);
    G->adj_list[G->node_num].first_edge = NULL;
    G->node_num++;
    printf("添加节点%s成功！\n", node_name);
    return G->node_num - 1;
}

// 3. 添加带权边到邻接表
void AddEdgeToList(AdjListGraph *G, int from, int to, int weight, int is_undirected) {
    if (from < 0 || from >= G->node_num || to < 0 || to >= G->node_num) {
        printf("节点索引无效！\n");
        return;
    }
    // 创建边节点
    EdgeNode *new_edge = (EdgeNode *)malloc(sizeof(EdgeNode));
    new_edge->adj_index = to;
    new_edge->weight = weight;
    new_edge->next = G->adj_list[from].first_edge;  // 头插法
    G->adj_list[from].first_edge = new_edge;
    G->edge_num++;
    printf("添加边%s->%s(权值%d)成功！\n", G->adj_list[from].node.name, G->adj_list[to].node.name, weight);
    
    // 无向图：添加反向边
    if (is_undirected) {
        EdgeNode *new_edge2 = (EdgeNode *)malloc(sizeof(EdgeNode));
        new_edge2->adj_index = from;
        new_edge2->weight = weight;
        new_edge2->next = G->adj_list[to].first_edge;
        G->adj_list[to].first_edge = new_edge2;
        G->edge_num++;
    }
}

// 4. 打印邻接表（方便截图）
void PrintAdjList(AdjListGraph *G) {
    printf("\n========== 邻接表 ==========\n");
    for (int i = 0; i < G->node_num; i++) {
        printf("%s -> ", G->adj_list[i].node.name);
        EdgeNode *p = G->adj_list[i].first_edge;
        while (p != NULL) {
            printf("%s(%d) -> ", G->adj_list[p->adj_index].node.name, p->weight);
            p = p->next;
        }
        printf("NULL\n");
    }
    printf("============================\n");
}

// ************************** 遍历操作（DFS/BFS） **************************
// DFS（邻接矩阵版）
void DFS_Matrix(AdjMatrixGraph *G, int start) {
    printf("%s ", G->nodes[start].name);
    visited[start] = 1;
    for (int i = 0; i < G->node_num; i++) {
        if (G->edges[start][i] != INF && !visited[i]) {
            DFS_Matrix(G, i);
        }
    }
}

// BFS（邻接矩阵版）
void BFS_Matrix(AdjMatrixGraph *G, int start) {
    int queue[MAX_NODE], front = 0, rear = 0;
    memset(visited, 0, sizeof(visited));  // 重置访问标记
    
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

// ************************** 主函数（测试） **************************
int main() {
    // ========== 1. 测试邻接矩阵（带权无向图） ==========
    AdjMatrixGraph undir_graph;
    InitAdjMatrix(&undir_graph);
    
    // 添加8个节点（ZHANGSAN拆分：Z、H、A1、N1、G、S、A2、N2）
    int z = AddNodeToMatrix(&undir_graph, "Z");
    int h = AddNodeToMatrix(&undir_graph, "H");
    int a1 = AddNodeToMatrix(&undir_graph, "A1");
    int n1 = AddNodeToMatrix(&undir_graph, "N1");
    int g = AddNodeToMatrix(&undir_graph, "G");
    int s = AddNodeToMatrix(&undir_graph, "S");
    int a2 = AddNodeToMatrix(&undir_graph, "A2");
    int n2 = AddNodeToMatrix(&undir_graph, "N2");
    
    // 添加带权边（无向图）
    AddEdgeToMatrix(&undir_graph, z, h, 2, 1);
    AddEdgeToMatrix(&undir_graph, h, a1, 5, 1);
    AddEdgeToMatrix(&undir_graph, a1, n1, 3, 1);
    AddEdgeToMatrix(&undir_graph, n1, g, 1, 1);
    AddEdgeToMatrix(&undir_graph, g, s, 4, 1);
    AddEdgeToMatrix(&undir_graph, s, a2, 6, 1);
    AddEdgeToMatrix(&undir_graph, a2, n2, 2, 1);
    AddEdgeToMatrix(&undir_graph, n2, z, 3, 1);
    
    // 打印邻接矩阵（截图用）
    PrintAdjMatrix(&undir_graph);
    
    // 查找节点
    int find_idx = FindNodeInMatrix(&undir_graph, "S");
    printf("\n查找节点S的索引：%d\n", find_idx);
    
    // 删除节点（示例：删除A1）
    DelNodeFromMatrix(&undir_graph, a1);
    PrintAdjMatrix(&undir_graph);  // 打印删除后的矩阵
    
    // DFS和BFS遍历
    memset(visited, 0, sizeof(visited));
    printf("\nDFS遍历（从Z开始）：");
    DFS_Matrix(&undir_graph, z);
    printf("\nBFS遍历（从Z开始）：");
    BFS_Matrix(&undir_graph, z);
    
    // ========== 2. 测试邻接表（带权有向图） ==========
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
    // 添加有向边
    AddEdgeToList(&dir_graph, 0, 1, 2, 0);  // Z→H(2)
    AddEdgeToList(&dir_graph, 1, 2, 5, 0);  // H→A1(5)
    PrintAdjList(&dir_graph);
    
    // 防止控制台闪退（适配Windows系统）
    system("pause");
    return 0;
}
