#include <stdio.h>
#include <stdlib.h>
#define MAX 20
struct Node { int vertex; struct Node* next; };
struct Node* adj[MAX];
int visited[MAX], n;
struct Node* createNode(int v) {
    struct Node* newNode = malloc(sizeof(struct Node));
    newNode->vertex = v; newNode->next = NULL;
    return newNode;
}
void addEdge(int u, int v) {
    struct Node* node = createNode(v);
    node->next = adj[u]; adj[u] = node;
    node = createNode(u);
    node->next = adj[v]; adj[v] = node;
}
void display() {
    for (int i = 0; i < n; i++) {
        printf("%d ->", i);
        for (struct Node* t = adj[i]; t; t = t->next) printf(" %d", t->vertex);
        printf("\n");
    }
}
void dfs(int v) {
    visited[v] = 1; printf("%d ", v);
    for (struct Node* t = adj[v]; t; t = t->next)
        if (!visited[t->vertex]) dfs(t->vertex);
}
void bfs(int start) {
    int queue[MAX], front = 0, rear = 0;
    visited[start] = 1; queue[rear++] = start;
    while (front < rear) {
        int v = queue[front++]; printf("%d ", v);
        for (struct Node* t = adj[v]; t; t = t->next)
            if (!visited[t->vertex]) { visited[t->vertex] = 1; queue[rear++] = t->vertex; }
    }
}
int main() {
    int edges, u, v, choice, start;
    printf("Enter number of vertices (max 20): "); scanf("%d", &n);
    for (int i = 0; i < n; i++) adj[i] = NULL;
    printf("Enter number of edges: "); scanf("%d", &edges);
    printf("Enter each edge as two vertices (u v):\n");
    for (int i = 0; i < edges; i++) { scanf("%d %d", &u, &v); addEdge(u, v); }
    while (1) {
        printf("\n1. Display Adjacency List\n2. DFS\n3. BFS\n4. Exit\nEnter your choice: ");
        scanf("%d", &choice);
        if (choice == 1) display();
        else if (choice == 2) {
            printf("Enter starting vertex: "); scanf("%d", &start);
            for (int i = 0; i < n; i++) visited[i] = 0;
            printf("DFS: "); dfs(start); printf("\n");
        } else if (choice == 3) {
            printf("Enter starting vertex: "); scanf("%d", &start);
            for (int i = 0; i < n; i++) visited[i] = 0;
            printf("BFS: "); bfs(start); printf("\n");
        } else if (choice == 4) break;
        else printf("Invalid choice\n");
    }
    return 0;
}