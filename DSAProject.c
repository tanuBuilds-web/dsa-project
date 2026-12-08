
#include <stdio.h>

#define MAX 20

int adj[MAX][MAX];
int visited[MAX];
int n;

// Create graph
void createGraph() {
    int edges, u, v;

    printf("Enter number of devices: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Invalid number of devices!\n");
        n = 0;
        return;
    }

    // Initialize matrix
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            adj[i][j] = 0;
        }
    }

    printf("Enter number of connections: ");
    scanf("%d", &edges);

    printf("Enter connections (device numbers 0 to %d):\n", n - 1);

    for (int i = 0; i < edges; i++) {
        scanf("%d %d", &u, &v);

        if (u >= 0 && u < n && v >= 0 && v < n && u != v) {
            adj[u][v] = 1;
            adj[v][u] = 1;
        } else {
            printf("Invalid connection. Try again.\n");
            i--;
        }
    }

    printf("\nNetwork graph created successfully!\n");
}

// Display adjacency matrix
void displayMatrix() {
    if (n == 0) {
        printf("Create graph first!\n");
        return;
    }

    printf("\nAdjacency Matrix:\n");

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", adj[i][j]);
        }
        printf("\n");
    }
}

// BFS traversal
void BFS(int start) {
    int queue[MAX];
    int front = 0, rear = 0;

    for (int i = 0; i < n; i++)
        visited[i] = 0;

    queue[rear++] = start;
    visited[start] = 1;

    printf("BFS Traversal: ");

    while (front < rear) {
        int current = queue[front++];

        printf("%c ", 'A' + current);

        for (int i = 0; i < n; i++) {
            if (adj[current][i] == 1 && !visited[i]) {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }
    }

    printf("\n");
}

// DFS traversal
void DFS(int vertex) {
    visited[vertex] = 1;

    printf("%c ", 'A' + vertex);

    for (int i = 0; i < n; i++) {
        if (adj[vertex][i] == 1 && !visited[i]) {
            DFS(i);
        }
    }
}

// Check network connectivity
void checkConnectivity() {
    for (int i = 0; i < n; i++)
        visited[i] = 0;

    int queue[MAX];
    int front = 0, rear = 0;
    int count = 0;

    queue[rear++] = 0;
    visited[0] = 1;

    while (front < rear) {
        int current = queue[front++];
        count++;

        for (int i = 0; i < n; i++) {
            if (adj[current][i] == 1 && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }

    if (count == n)
        printf("Network is FULLY CONNECTED.\n");
    else
        printf("Network is NOT FULLY CONNECTED.\n");
}

// Main function
int main() {
    int choice, start;

    while (1) {
        printf("\n===== NETWORK CONNECTIVITY ANALYZER =====\n");
        printf("1. Create Network Graph\n");
        printf("2. Display Adjacency Matrix\n");
        printf("3. BFS Traversal\n");
        printf("4. DFS Traversal\n");
        printf("5. Check Network Connectivity\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                createGraph();
                break;

            case 2:
                displayMatrix();
                break;

            case 3:
                if (n == 0) {
                    printf("Create graph first!\n");
                    break;
                }

                printf("Enter starting device (0 to %d): ", n - 1);
                scanf("%d", &start);

                if (start >= 0 && start < n)
                    BFS(start);
                else
                    printf("Invalid device!\n");
                break;

            case 4:
                if (n == 0) {
                    printf("Create graph first!\n");
                    break;
                }

                printf("Enter starting device (0 to %d): ", n - 1);
                scanf("%d", &start);

                if (start >= 0 && start < n) {
                    for (int i = 0; i < n; i++)
                        visited[i] = 0;

                    printf("DFS Traversal: ");
                    DFS(start);
                    printf("\n");
                } else {
                    printf("Invalid device!\n");
                }
                break;

            case 5:
                if (n > 0)
                    checkConnectivity();
                else
                    printf("Create graph first!\n");
                break;

            case 6:
                printf("Thank you for using Network Analyzer!\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
