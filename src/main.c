#include <stdio.h>
#include <locale.h>
#include <windows.h>
#include "graph.h"

#define DATA_FILE "data/scenic_data.txt"
static void line(char *s, int n) { if (fgets(s,n,stdin)) { int i=0; while(s[i] && s[i]!='\n' && s[i]!='\r')++i; s[i]='\0'; } }
static void menu(void) { puts("\n========== 景区路径规划系统 =========="); puts("1. 查看景点    2. 查看道路    3. 新增景点"); puts("4. 修改景点    5. 删除景点    6. 新增/更新道路"); puts("7. 删除道路    8. Dijkstra 最短路径  9. DFS 遍历"); puts("10. BFS 遍历   11. 保存数据  12. 恢复实训示例数据"); puts("13. Floyd 全源最短路径  14. Prim 最小生成树"); puts("0. 退出"); printf("请选择："); }
int main(void) {
    Graph g; int choice, distance; char a[NAME_LEN],b[NAME_LEN],desc[DESC_LEN];
    /* 固定控制台读写代码页，避免 CMD/IDE 默认 GBK 导致中文乱码。 */
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF-8");
    initGraph(&g);
    if (!loadGraph(&g, DATA_FILE)) { loadDemoData(&g); saveGraph(&g, DATA_FILE); }
    puts("欢迎使用景区路径规划系统！");
    for (;;) { menu(); if (scanf("%d",&choice)!=1) { while(getchar()!='\n'); continue; } getchar(); if(choice==0)break;
        if(choice==1) printAttractions(&g); else if(choice==2) printRoads(&g); else if(choice==9) traverseDFS(&g); else if(choice==10) traverseBFS(&g); else if(choice==11) puts(saveGraph(&g,DATA_FILE)?"保存成功。":"保存失败。"); else if(choice==12){loadDemoData(&g);puts("已恢复实训示例数据。");} else if(choice==13) floydShortestPaths(&g); else if(choice==14) primMinimumSpanningTree(&g);
        else if(choice==3){printf("景点名称：");line(a,NAME_LEN);printf("景点简介：");line(desc,DESC_LEN);puts(addVertex(&g,a,desc)?"新增成功。":"新增失败：名称为空、重复或容量已满。");}
        else if(choice==4){printf("原景点名称：");line(a,NAME_LEN);printf("新名称：");line(b,NAME_LEN);printf("新简介：");line(desc,DESC_LEN);puts(updateAttraction(&g,a,b,desc)?"修改成功。":"修改失败。");}
        else if(choice==5){printf("景点名称：");line(a,NAME_LEN);puts(removeVertex(&g,a)?"删除成功。":"未找到该景点。");}
        else if(choice==6){printf("起点：");line(a,NAME_LEN);printf("终点：");line(b,NAME_LEN);printf("距离（米）：");scanf("%d",&distance);getchar();puts(addRoad(&g,a,b,distance)?"道路已保存。":"保存失败，请检查景点与距离。");}
        else if(choice==7){printf("起点：");line(a,NAME_LEN);printf("终点：");line(b,NAME_LEN);puts(removeRoad(&g,a,b)?"道路已删除。":"未找到该道路。");}
        else if(choice==8){printf("起点：");line(a,NAME_LEN);printf("终点：");line(b,NAME_LEN);if(!shortestPath(&g,a,b))puts("未找到输入的景点。");}
        else puts("无效选择。");
    }
    saveGraph(&g,DATA_FILE); destroyGraph(&g); puts("数据已保存，再见！"); return 0;
}
