#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX 20

typedef struct Node {
    int dest;
    struct Node* next;
} Node;

typedef struct Graph {
    int count;
    char names[MAX][40];
    Node* adj[MAX];
} Graph;

Node* newNode(int dest) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->dest = dest;
    n->next = NULL;
    return n;
}

int addBuilding(Graph* g, const char* name) {
    if (g->count >= MAX) return -1;
    strcpy(g->names[g->count], name);
    g->adj[g->count] = NULL;
    return g->count++;
}

void addEdge(Graph* g, int u, int v) {
    if (u < 0 || v < 0 || u >= g->count || v >= g->count || u == v) return;
    Node* n1 = newNode(v);
    n1->next = g->adj[u];
    g->adj[u] = n1;

    Node* n2 = newNode(u);
    n2->next = g->adj[v];
    g->adj[v] = n2;
}

void displayMap(Graph* g) {
    printf("\n--- Campus Adjacency List ---\n");
    for (int i = 0; i < g->count; i++) {
        printf("[%d] %-18s -> ", i, g->names[i]);
        for (Node* t = g->adj[i]; t; t = t->next)
            printf("%s%s", g->names[t->dest], t->next ? " <-> " : "");
        printf("\n");
    }
}

void bfsShortestPath(Graph* g, int start, int end) {
    bool vis[MAX] = {false};
    int parent[MAX], q[MAX], front = 0, rear = 0;
    for (int i = 0; i < MAX; i++) parent[i] = -1;

    vis[start] = true;
    q[rear++] = start;

    while (front < rear) {
        int curr = q[front++];
        if (curr == end) break;
        for (Node* t = g->adj[curr]; t; t = t->next) {
            if (!vis[t->dest]) {
                vis[t->dest] = true;
                parent[t->dest] = curr;
                q[rear++] = t->dest;
            }
        }
    }

    if (!vis[end]) {
        printf("\n[!] No route found.\n");
        return;
    }

    int path[MAX], len = 0;
    for (int v = end; v != -1; v = parent[v]) path[len++] = v;

    printf("\nShortest Route (%d steps): ", len - 1);
    for (int i = len - 1; i >= 0; i--)
        printf("%s%s", g->names[path[i]], i > 0 ? " -> " : "\n");
}

void dfsHelper(Graph* g, int v, bool vis[]) {
    vis[v] = true;
    printf(" -> %s", g->names[v]);
    for (Node* t = g->adj[v]; t; t = t->next)
        if (!vis[t->dest]) dfsHelper(g, t->dest, vis);
}

void dfsExplore(Graph* g, int start) {
    bool vis[MAX] = {false};
    printf("\nDFS Reachability from %s:\n", g->names[start]);
    dfsHelper(g, start, vis);
    printf("\n");
}

void initCampus(Graph* g) {
    g->count = 0;
    int gate  = addBuilding(g, "Main Gate");
    int admin = addBuilding(g, "Admin Block");
    int cs    = addBuilding(g, "CS Department");
    int lib   = addBuilding(g, "Central Library");
    int lab   = addBuilding(g, "DSA Lab");
    int cafe  = addBuilding(g, "Cafeteria");
    int host  = addBuilding(g, "Hostel");

    addEdge(g, gate, admin);
    addEdge(g, admin, cs);
    addEdge(g, admin, lib);
    addEdge(g, cs, lab);
    addEdge(g, cs, cafe);
    addEdge(g, lib, lab);
    addEdge(g, cafe, host);
}

int main() {
    Graph campus;
    initCampus(&campus);
    int ch, u, v;
    char name[40];

    while (1) {
        printf("\n=== SMART CAMPUS NAVIGATION ===\n");
        printf("1. View Campus Map (Adjacency List)\n");
        printf("2. Shortest Route (BFS)\n");
        printf("3. Explore Campus (DFS)\n");
        printf("4. Add Building\n");
        printf("5. Add Pathway\n");
        printf("0. Exit\nChoice: ");
        scanf("%d", &ch);

        if (ch == 0) break;
        switch (ch) {
            case 1:
                displayMap(&campus);
                break;
            case 2:
                displayMap(&campus);
                printf("Start ID & Destination ID: ");
                scanf("%d %d", &u, &v);
                bfsShortestPath(&campus, u, v);
                break;
            case 3:
                displayMap(&campus);
                printf("Start ID for DFS: ");
                scanf("%d", &u);
                dfsExplore(&campus, u);
                break;
            case 4:
                printf("Building Name (no spaces, e.g. Auditorium): ");
                scanf("%39s", name);
                printf("Added [%d] %s\n", addBuilding(&campus, name), name);
                break;
            case 5:
                printf("Enter two Building IDs to connect: ");
                scanf("%d %d", &u, &v);
                addEdge(&campus, u, v);
                printf("Pathway connected.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}