#include "head.h"
/*
并查集：
    如何实现”集合的关系“
    ”并查集“的代码实现
    ”并查集“的优化
*/
//双亲表示法
typedef struct{
    ELemType data;
    int parent;
}PTNode;
typedef struct{
    PTNode nodes[MaxSize]; //用于双亲表示
    int n ;
}PTree;

/*
并查集就是用这个双亲表示法来进行存储
那么直线并和查的两个操作
    FIND 查操作 就一直向上找双亲 一直到双亲的下标等于-2
    Union 并操作 就给FIND 到的那个那个东西的下标成你想并的那个数组的下标 
*/

//并查集的初始化
//并查集在最初的时候 还没有进行分类的时候 所有的元素 都事属于自己的 所以下标都是-1 
//所以在进行初始化的时候可以用for循环直接边写
#define SIZE 13

int UFSet[SIZE];

void Initial(int S[])
{
    for(int i=0;i<SIZE;i++)
        S[i] = -1;
}

int FInd(int S[],int x){
    while (S[x] >= 0) { //循环找到x的根
        x = S[x]
    }
    return x;
}

void Union(int S[],int Root1,int Root2){
    //要求root1和root2是两个不同的集合
    if (Root1 == Root2) {
        return;
    }
    S[Root2] = Root1;
}
