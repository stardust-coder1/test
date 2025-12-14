#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODE 100  // 最大节点数（根据文本字符数调整）

// 哈夫曼树节点结构体
typedef struct {
    char ch;          // 字符（'\0'表示非叶子节点）
    int weight;       // 权值（字符频率）
    int parent;       // 父节点索引
    int left;         // 左孩子索引
    int right;        // 右孩子索引
} HuffmanNode;

// 哈夫曼编码结构体
typedef struct {
    char ch;          // 对应字符
    int weight;       // 字符频率（新增：存储频率，避免依赖外部数组）
    char code[20];    // 哈夫曼编码
} HuffmanCode;

// 自定义字符串反转函数（替代strrev，解决兼容性问题）
void StrRev(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len/2; i++) {
        char temp = str[i];
        str[i] = str[len-1-i];
        str[len-1-i] = temp;
    }
}

// 1. 统计文本中字符频率
void CountCharFreq(char *text, int freq[], int *char_num, char chars[]) {
    int len = strlen(text);
    int i;
    *char_num = 0;

    // 初始化频率数组
    for (i = 0; i < 256; i++) {
        freq[i] = 0;
    }

    // 统计每个字符的频率
    for (i = 0; i < len; i++) {
        freq[(unsigned char)text[i]]++;
    }

    // 提取有频率的字符
    for (i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            chars[*char_num] = (char)i;
            (*char_num)++;
        }
    }
}

// 2. 初始化哈夫曼树节点
void InitHuffmanTree(HuffmanNode *ht, int char_num, char chars[], int freq[]) {
    int i;
    int total_node = 2 * char_num - 1;  // 哈夫曼树总节点数

    // 初始化所有节点
    for (i = 0; i < total_node; i++) {
        ht[i].parent = -1;
        ht[i].left = -1;
        ht[i].right = -1;
        ht[i].weight = 0;
        ht[i].ch = '\0';
    }

    // 初始化叶子节点（字符+频率）
    for (i = 0; i < char_num; i++) {
        ht[i].ch = chars[i];
        ht[i].weight = freq[(unsigned char)chars[i]];
    }
}

// 3. 选择两个权值最小且无父节点的节点
void SelectMin(HuffmanNode *ht, int n, int *min1, int *min2) {
    int i, min_weight = 0x7fffffff;

    // 找第一个最小值
    for (i = 0; i < n; i++) {
        if (ht[i].parent == -1 && ht[i].weight < min_weight) {
            min_weight = ht[i].weight;
            *min1 = i;
        }
    }

    // 找第二个最小值
    min_weight = 0x7fffffff;
    for (i = 0; i < n; i++) {
        if (ht[i].parent == -1 && ht[i].weight < min_weight && i != *min1) {
            min_weight = ht[i].weight;
            *min2 = i;
        }
    }

    // 保证min1 < min2（方便后续处理）
    if (*min1 > *min2) {
        int temp = *min1;
        *min1 = *min2;
        *min2 = temp;
    }
}

// 4. 构建哈夫曼树
void CreateHuffmanTree(HuffmanNode *ht, int char_num, char chars[], int freq[]) {
    int total_node = 2 * char_num - 1;
    int i, min1, min2;

    // 初始化叶子节点
    InitHuffmanTree(ht, char_num, chars, freq);

    // 合并节点生成哈夫曼树
    for (i = char_num; i < total_node; i++) {
        // 选两个权值最小的节点
        SelectMin(ht, i, &min1, &min2);

        // 构建新节点
        ht[min1].parent = i;
        ht[min2].parent = i;
        ht[i].left = min1;
        ht[i].right = min2;
        ht[i].weight = ht[min1].weight + ht[min2].weight;
    }
}

// 5. 生成哈夫曼编码（同时存储频率）
void CreateHuffmanCode(HuffmanNode *ht, int char_num, HuffmanCode *hc) {
    int i, j, parent;
    char code[20];
    int code_len;

    // 为每个字符生成编码
    for (i = 0; i < char_num; i++) {
        hc[i].ch = ht[i].ch;
        hc[i].weight = ht[i].weight;  // 存储频率到HuffmanCode中
        code_len = 0;
        j = i;

        // 从叶子节点回溯到根节点
        while ((parent = ht[j].parent) != -1) {
            if (ht[parent].left == j) {
                code[code_len++] = '0';
            } else {
                code[code_len++] = '1';
            }
            j = parent;
        }

        // 反转编码（回溯得到的是逆序）
        code[code_len] = '\0';
        StrRev(code);
        strcpy(hc[i].code, code);
    }
}

// 6. 打印哈夫曼编码表（无需依赖外部ht数组）
void PrintHuffmanCode(HuffmanCode *hc, int char_num) {
    printf("========== 哈夫曼编码表 ==========\n");
    printf("字符\t频率\t哈夫曼编码\n");
    for (int i = 0; i < char_num; i++) {
        // 特殊字符显示（如空格、逗号）
        if (hc[i].ch == ' ') {
            printf("空格\t");
        } else if (hc[i].ch == '\n') {
            printf("换行\t");
        } else {
            printf("%c\t", hc[i].ch);
        }
        // 直接用HuffmanCode中存储的频率
        printf("%d\t%s\n", hc[i].weight, hc[i].code);
    }
    printf("==================================\n");
}

// 主函数（测试）
int main() {
    // 测试文本（朱自清《春》片段，可替换为任意文本）
    char text[] = "盼望着，盼望着，东风来了，春天的脚步近了。一切都像刚睡醒的样子，欣欣然张开了眼。山朗润起来了，水涨起来了，太阳的脸红起来了。";
    int freq[256];          // 字符频率数组
    int char_num;           // 不同字符的数量
    char chars[MAX_NODE];   // 存储不同的字符
    HuffmanNode ht[MAX_NODE * 2];  // 哈夫曼树节点
    HuffmanCode hc[MAX_NODE];      // 哈夫曼编码

    // 1. 统计字符频率
    CountCharFreq(text, freq, &char_num, chars);

    // 2. 构建哈夫曼树
    CreateHuffmanTree(ht, char_num, chars, freq);

    // 3. 生成哈夫曼编码
    CreateHuffmanCode(ht, char_num, hc);

    // 4. 打印编码表
    PrintHuffmanCode(hc, char_num);

    system("pause");  // 防止控制台闪退
    return 0;
}
