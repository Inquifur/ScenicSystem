#ifndef GRAPH_H
#define GRAPH_H

#define MAX_VERTEX 100
#define NAME_LEN 64
#define DESC_LEN 256
#define INF 0x3f3f3f3f

typedef struct EdgeNode {
    int adjvex;
    int weight;
    struct EdgeNode *next;
} EdgeNode;

typedef struct VertexNode {
    char name[NAME_LEN];
    char description[DESC_LEN];
    EdgeNode *firstEdge;
} VertexNode;

typedef struct {
    VertexNode vertex[MAX_VERTEX];
    int vertexNum;
    int edgeNum;
} Graph;

void initGraph(Graph *g);
void destroyGraph(Graph *g);
int findVertex(const Graph *g, const char *name);
int addVertex(Graph *g, const char *name, const char *description);
int removeVertex(Graph *g, const char *name);
int addRoad(Graph *g, const char *from, const char *to, int distance);
int removeRoad(Graph *g, const char *from, const char *to);
int updateAttraction(Graph *g, const char *name, const char *newName, const char *description);
void printAttractions(const Graph *g);
void printRoads(const Graph *g);
void traverseDFS(const Graph *g);
void traverseBFS(const Graph *g);
int shortestPath(const Graph *g, const char *from, const char *to);
void floydShortestPaths(const Graph *g);
void primMinimumSpanningTree(const Graph *g);
int saveGraph(const Graph *g, const char *filename);
int loadGraph(Graph *g, const char *filename);
void loadDemoData(Graph *g);

#endif
