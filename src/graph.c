#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static EdgeNode *newEdge(int to, int weight) {
    EdgeNode *edge = (EdgeNode *)malloc(sizeof(EdgeNode));
    if (edge) { edge->adjvex = to; edge->weight = weight; edge->next = NULL; }
    return edge;
}

static void clearEdges(VertexNode *v) {
    EdgeNode *p = v->firstEdge;
    while (p) { EdgeNode *next = p->next; free(p); p = next; }
    v->firstEdge = NULL;
}

void initGraph(Graph *g) {
    int i;
    g->vertexNum = g->edgeNum = 0;
    for (i = 0; i < MAX_VERTEX; ++i) {
        g->vertex[i].name[0] = '\0';
        g->vertex[i].description[0] = '\0';
        g->vertex[i].firstEdge = NULL;
    }
}

void destroyGraph(Graph *g) {
    int i;
    for (i = 0; i < g->vertexNum; ++i) clearEdges(&g->vertex[i]);
    g->vertexNum = g->edgeNum = 0;
}

int findVertex(const Graph *g, const char *name) {
    int i;
    for (i = 0; i < g->vertexNum; ++i)
        if (strcmp(g->vertex[i].name, name) == 0) return i;
    return -1;
}

int addVertex(Graph *g, const char *name, const char *description) {
    VertexNode *v;
    if (!name[0] || g->vertexNum >= MAX_VERTEX || findVertex(g, name) >= 0) return 0;
    v = &g->vertex[g->vertexNum++];
    snprintf(v->name, NAME_LEN, "%s", name);
    snprintf(v->description, DESC_LEN, "%s", description ? description : "");
    v->firstEdge = NULL;
    return 1;
}

static int removeDirectedEdge(Graph *g, int from, int to) {
    EdgeNode **p = &g->vertex[from].firstEdge;
    while (*p) {
        if ((*p)->adjvex == to) { EdgeNode *old = *p; *p = old->next; free(old); return 1; }
        p = &(*p)->next;
    }
    return 0;
}

int addRoad(Graph *g, const char *from, const char *to, int distance) {
    int a = findVertex(g, from), b = findVertex(g, to);
    EdgeNode *ab, *ba;
    int existed;
    if (a < 0 || b < 0 || a == b || distance <= 0) return 0;
    existed = removeDirectedEdge(g, a, b);
    removeDirectedEdge(g, b, a);
    ab = newEdge(b, distance); ba = newEdge(a, distance);
    if (!ab || !ba) { free(ab); free(ba); return 0; }
    ab->next = g->vertex[a].firstEdge; g->vertex[a].firstEdge = ab;
    ba->next = g->vertex[b].firstEdge; g->vertex[b].firstEdge = ba;
    if (!existed) ++g->edgeNum;
    return 1;
}

int removeRoad(Graph *g, const char *from, const char *to) {
    int a = findVertex(g, from), b = findVertex(g, to);
    if (a < 0 || b < 0 || !removeDirectedEdge(g, a, b)) return 0;
    removeDirectedEdge(g, b, a); --g->edgeNum; return 1;
}

int removeVertex(Graph *g, const char *name) {
    int i, j, index = findVertex(g, name);
    EdgeNode *p;
    if (index < 0) return 0;
    clearEdges(&g->vertex[index]);
    for (i = 0; i < g->vertexNum; ++i) {
        if (i == index) continue;
        while (removeDirectedEdge(g, i, index)) --g->edgeNum;
        for (p = g->vertex[i].firstEdge; p; p = p->next) if (p->adjvex > index) --p->adjvex;
    }
    for (j = index; j < g->vertexNum - 1; ++j) g->vertex[j] = g->vertex[j + 1];
    --g->vertexNum;
    return 1;
}

int updateAttraction(Graph *g, const char *name, const char *newName, const char *description) {
    int i = findVertex(g, name);
    if (i < 0 || !newName[0] || (strcmp(name, newName) && findVertex(g, newName) >= 0)) return 0;
    snprintf(g->vertex[i].name, NAME_LEN, "%s", newName);
    snprintf(g->vertex[i].description, DESC_LEN, "%s", description);
    return 1;
}

void printAttractions(const Graph *g) {
    int i;
    printf("\n景点列表（%d 个）\n", g->vertexNum);
    for (i = 0; i < g->vertexNum; ++i) printf("%2d. %s：%s\n", i + 1, g->vertex[i].name, g->vertex[i].description);
}

void printRoads(const Graph *g) {
    int i; EdgeNode *p;
    printf("\n道路列表（%d 条）\n", g->edgeNum);
    for (i = 0; i < g->vertexNum; ++i)
        for (p = g->vertex[i].firstEdge; p; p = p->next)
            if (i < p->adjvex) printf("%s <-> %s：%d 米\n", g->vertex[i].name, g->vertex[p->adjvex].name, p->weight);
}

static void dfs(const Graph *g, int v, int visited[]) {
    EdgeNode *p; visited[v] = 1; printf("%s  ", g->vertex[v].name);
    for (p = g->vertex[v].firstEdge; p; p = p->next) if (!visited[p->adjvex]) dfs(g, p->adjvex, visited);
}
void traverseDFS(const Graph *g) { int v[100] = {0}, i; printf("DFS："); for (i=0;i<g->vertexNum;++i) if(!v[i]) dfs(g,i,v); printf("\n"); }
void traverseBFS(const Graph *g) { int v[100]={0}, q[100], h, t, i; EdgeNode *p; printf("BFS："); for(i=0;i<g->vertexNum;++i) if(!v[i]) { h=t=0;q[t++]=i;v[i]=1;while(h<t){int x=q[h++];printf("%s  ",g->vertex[x].name);for(p=g->vertex[x].firstEdge;p;p=p->next)if(!v[p->adjvex]){v[p->adjvex]=1;q[t++]=p->adjvex;}}} printf("\n"); }

int shortestPath(const Graph *g, const char *from, const char *to) {
    int s=findVertex(g,from), d=findVertex(g,to), dist[100], prev[100], used[100]={0}, path[100], n=0, i, k; EdgeNode *p;
    if(s<0||d<0) return 0;
    for(i=0;i<g->vertexNum;++i){dist[i]=INF;prev[i]=-1;} dist[s]=0;
    for(i=0;i<g->vertexNum;++i){int u=-1;for(k=0;k<g->vertexNum;++k)if(!used[k]&&(u<0||dist[k]<dist[u]))u=k;if(u<0||dist[u]==INF)break;used[u]=1;for(p=g->vertex[u].firstEdge;p;p=p->next)if(!used[p->adjvex]&&dist[u]+p->weight<dist[p->adjvex]){dist[p->adjvex]=dist[u]+p->weight;prev[p->adjvex]=u;}}
    if(dist[d]==INF) { printf("两景点之间暂不可达。\n"); return 1; }
    for(i=d;i>=0;i=prev[i]) path[n++]=i;
    printf("最短距离：%d 米\n推荐路线：",dist[d]); for(i=n-1;i>=0;--i) printf("%s%s",g->vertex[path[i]].name,i?" -> ":"\n"); return 1;
}

void floydShortestPaths(const Graph *g) {
    int dist[MAX_VERTEX][MAX_VERTEX], i, j, k;
    EdgeNode *p;
    for (i = 0; i < g->vertexNum; ++i)
        for (j = 0; j < g->vertexNum; ++j) dist[i][j] = i == j ? 0 : INF;
    for (i = 0; i < g->vertexNum; ++i)
        for (p = g->vertex[i].firstEdge; p; p = p->next) dist[i][p->adjvex] = p->weight;
    for (k = 0; k < g->vertexNum; ++k)
        for (i = 0; i < g->vertexNum; ++i)
            for (j = 0; j < g->vertexNum; ++j)
                if (dist[i][k] < INF && dist[k][j] < INF && dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];
    printf("\nFloyd 全源最短距离矩阵（单位：米）\n%-14s", "起点\\终点");
    for (j = 0; j < g->vertexNum; ++j) printf("%-14s", g->vertex[j].name);
    putchar('\n');
    for (i = 0; i < g->vertexNum; ++i) {
        printf("%-14s", g->vertex[i].name);
        for (j = 0; j < g->vertexNum; ++j) {
            if (dist[i][j] == INF) printf("%-14s", "不可达"); else printf("%-14d", dist[i][j]);
        }
        putchar('\n');
    }
}

void primMinimumSpanningTree(const Graph *g) {
    int low[MAX_VERTEX], parent[MAX_VERTEX], used[MAX_VERTEX] = {0};
    int i, j, total = 0, selected = 0, u;
    EdgeNode *p;
    if (!g->vertexNum) { puts("图为空。"); return; }
    for (i = 0; i < g->vertexNum; ++i) { low[i] = INF; parent[i] = -1; }
    low[0] = 0;
    puts("\nPrim 最小生成树：");
    for (i = 0; i < g->vertexNum; ++i) {
        u = -1;
        for (j = 0; j < g->vertexNum; ++j) if (!used[j] && (u < 0 || low[j] < low[u])) u = j;
        if (u < 0 || low[u] == INF) { puts("图不连通，无法生成覆盖全部景点的最小生成树。"); return; }
        used[u] = 1;
        if (parent[u] >= 0) { printf("%s <-> %s：%d 米\n", g->vertex[parent[u]].name, g->vertex[u].name, low[u]); total += low[u]; ++selected; }
        for (p = g->vertex[u].firstEdge; p; p = p->next)
            if (!used[p->adjvex] && p->weight < low[p->adjvex]) { low[p->adjvex] = p->weight; parent[p->adjvex] = u; }
    }
    printf("共 %d 条道路，总长度：%d 米\n", selected, total);
}

int saveGraph(const Graph *g, const char *filename) {
    FILE *fp=fopen(filename,"w"); int i; EdgeNode *p; if(!fp)return 0;
    fprintf(fp,"%d\n",g->vertexNum); for(i=0;i<g->vertexNum;++i)fprintf(fp,"%s\t%s\n",g->vertex[i].name,g->vertex[i].description);
    fprintf(fp,"%d\n",g->edgeNum); for(i=0;i<g->vertexNum;++i)for(p=g->vertex[i].firstEdge;p;p=p->next)if(i<p->adjvex)fprintf(fp,"%d %d %d\n",i,p->adjvex,p->weight); fclose(fp);return 1;
}
int loadGraph(Graph *g, const char *filename) {
    FILE *fp=fopen(filename,"r"); int n,m,i,a,b,w; char name[NAME_LEN],desc[DESC_LEN]; if(!fp)return 0; destroyGraph(g); if(fscanf(fp,"%d\n",&n)!=1||n<0||n>MAX_VERTEX){fclose(fp);return 0;} for(i=0;i<n;++i){if(fscanf(fp,"%63[^\t]\t%255[^\n]\n",name,desc)!=2||!addVertex(g,name,desc)){fclose(fp);return 0;}} if(fscanf(fp,"%d\n",&m)!=1){fclose(fp);return 0;} for(i=0;i<m;++i){if(fscanf(fp,"%d %d %d",&a,&b,&w)!=3||a<0||b<0||a>=n||b>=n){fclose(fp);return 0;} addRoad(g,g->vertex[a].name,g->vertex[b].name,w);} fclose(fp);return 1;
}
void loadDemoData(Graph *g) { initGraph(g); addVertex(g,"景点1","景区入口与游客服务中心");addVertex(g,"景点2","文化展示区");addVertex(g,"景点3","湖畔休闲区");addVertex(g,"景点4","古建筑景观");addVertex(g,"景点5","餐饮服务区");addVertex(g,"景点6","花海景观区");addVertex(g,"景点7","儿童游乐区");addVertex(g,"景点8","山顶观景台");addRoad(g,"景点1","景点2",9);addRoad(g,"景点1","景点3",8);addRoad(g,"景点2","景点4",7);addRoad(g,"景点2","景点5",6);addRoad(g,"景点3","景点6",4);addRoad(g,"景点3","景点7",5);addRoad(g,"景点4","景点8",11);addRoad(g,"景点5","景点8",3);addRoad(g,"景点6","景点7",7); }
