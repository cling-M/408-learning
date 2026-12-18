#include "./head.h"
//思想：参考树的深度优先遍历 在程序中跑出来一个“程序栈”
//给树当中的什么左孩子 右孩子 直接改变成 它的下一个节点 利用下面两个函数进行操作

//FirstNeighbor(G,x) 求图中顶点x的第一个邻接点，若有则返回顶点号，若x没有邻接点或图中不存在x，则返回-1 
//NextNeighbor(G,x,y) 假设图G中顶点y是顶点x的一个邻接点 返回除x以外顶点x的下一个邻接点的顶点号，若y是x的最后一个邻接点，则返回-1
#define MAX_VERTUX_NUM 100
bool visited[MAX_VERTUX_NUM];
void DFS(Graph G,int v){
    visit(v);
    visited[v] = true;
    for(w = FirstNeighbor(G,v);w>=0;w = NextNeighbor(G,v,w)){
        if(!visited[w]){
            DFS(G,w);
        }
    }
}
//深度优先遍历 本质是创建一个函数调用栈 
//如果发现 这个邻接的顶点 它还连接着其他的顶点 那么 就在栈上继续往上添加 
//那么到尽头就往回退 一直到回到原点 那么就切换方向 去另一边
//这个深度优先遍历和广度优先遍历的区别就是
//深度优先遍历 可以看成一根一根的 一次先吃完第一根 一次先吃完第二跟 
//广度优先遍历 可以看成是共同的 一起的往前推 所以他需要借助 队列去完成

//图的深度遍历 和 树的先跟遍历差不多
/*void PreOrder(TreeNode *R){
    if (R!=NULL) {
        visit(R);
        while (R还有下一个子树T) {
            PreOrder(T)
        }
    }
}
*/
void DFSTraverse(Graph G){
    for(v=0;v<G.vexnum;++v){
        visited[v] = false; //初始化已访问标记数据
    }
    for(v=0;v<G.vexnum;++v){  //这个代码是从0开始遍历的 根据实际的存储情况来修改 
        if (!visited[v]) {
            DFS(G,v);
        }
    }
}
//空间复杂度：来自函数调用栈，最坏情况，递归深度O(V)
//空间复杂度 最好情况 O(1)
