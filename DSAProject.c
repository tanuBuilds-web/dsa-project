
#include <stdio.h>

#define MAX 10

int graph[MAX][MAX];
int visited[MAX];
int n;

// Create the network
void createGraph()
{
    int i, j;

    printf("Enter number of computers: ");
    scanf("%d", &n);

    printf("\nEnter network connections (0 or 1):\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            scanf("%d", &graph[i][j]);
        }
    }
}

// Display adjacency matrix
void displayGraph()
{
    int i, j;

    printf("\nAdjacency Matrix:\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }
}

// Breadth First Search
void BFS(int start)
{
    int queue[MAX];
    int front = 0, rear = 0;
    int i;

    for(i = 0; i < n; i++)
        visited[i] = 0;

    queue[rear++] = start;
    visited[start] = 1;

    printf("\nBFS Traversal: ");

    while(front < rear)
    {
        int current = queue[front++];

        printf("%d ", current);

        for(i = 0; i < n; i++)
        {
            if(graph[current][i] == 1 && visited[i] == 0)
            {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }
    }
}

// Depth First Search
void DFS(int current)
{
    int i;

    visited[current] = 1;
    printf("%d ", current);

    for(i = 0; i < n; i++)
    {
        if(graph[current][i] == 1 && visited[i] == 0)
        {
            DFS(i);
        }
    }
}

// Main function
int main()
{
    int start, i, choice;

    createGraph();

    while(1)
    {
        printf("\n\n--- Network Connectivity Analyzer ---\n");
        printf("1. Display Network\n");
        printf("2. BFS Traversal\n");
        printf("3. DFS Traversal\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                displayGraph();
                break;

            case 2:
                printf("Enter starting computer (0 to %d): ", n-1);
                scanf("%d", &start);

                if(start >= 0 && start < n)
                    BFS(start);
                else
                    printf("Invalid computer number!");
                break;

            case 3:
                printf("Enter starting computer (0 to %d): ", n-1);
                scanf("%d", &start);

                if(start >= 0 && start < n)
                {
                    for(i = 0; i < n; i++)
                        visited[i] = 0;

                    printf("\nDFS Traversal: ");
                    DFS(start);
                }
                else
                    printf("Invalid computer number!");
                break;

            case 4:
                printf("Program Closed.");
                return 0;

            default:
                printf("Invalid choice!");
        }
    }

    return 0;
}
