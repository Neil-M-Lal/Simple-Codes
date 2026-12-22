#include <stdio.h>

int main() {
    int graph[10][10], indegree[10];
    int queue[10], front, rear;
    int n, u, count, choice, v;

    printf("Enter the number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix:\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    while (1) {
        printf("\n--- TOPOLOGICAL SORT MENU ---\n");
        printf("1. Find Topological Order (and check Cycle/DAG)\n");
        printf("2. Print Indegree & Outdegree of all vertices\n");
        printf("3. Print Adjacent Vertices of a vertex\n");
        printf("4. Print Source (indegree=0) & Sink (outdegree=0) vertices\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Reset indegree array every time we run Topological Sort
                for (int i = 1; i <= n; i++) {
                    indegree[i] = 0;
                    for (int j = 1; j <= n; j++) {
                        if (graph[j][i] == 1) {
                            indegree[i]++;
                        }
                    }
                }

                front = 0;
                rear = -1;
                count = 0;

                // Push all vertices with 0 incoming edges into queue
                for (int i = 1; i <= n; i++) {
                    if (indegree[i] == 0) {
                        queue[++rear] = i;
                    }
                }

                printf("Topological Order: ");
                while (front <= rear) {
                    u = queue[front++];
                    printf("%d ", u);
                    count++;

                    // Reduce indegree of neighbors
                    for (int i = 1; i <= n; i++) {
                        if (graph[u][i] == 1) {
                            indegree[i]--; // Fixed from indegree[j]-- in notebook
                            if (indegree[i] == 0) {
                                queue[++rear] = i;
                            }
                        }
                    }
                }
                printf("\n");

                if (count != n) {
                    printf("Cycle detected! Topological sort not possible (Not a DAG).\n");
                }
                break;

            case 2:
                printf("\nVertex\tIndegree\tOutdegree\n");
                for (int i = 1; i <= n; i++) {
                    int in = 0, out = 0;
                    for (int j = 1; j <= n; j++) {
                        if (graph[j][i] == 1) in++;   // Column sum = incoming edges
                        if (graph[i][j] == 1) out++;  // Row sum = outgoing edges
                    }
                    printf("%d\t%d\t\t%d\n", i, in, out);
                }
                break;

            case 3:
                printf("Enter vertex (1 to %d): ", n);
                scanf("%d", &v);
                printf("Adjacent vertices (outgoing from %d): ", v);
                for (int j = 1; j <= n; j++) {
                    if (graph[v][j] == 1) {

                        
                        printf("%d ", j);
                    }
                }
                printf("\n");
                break;

            case 4:
                printf("Source vertices (Indegree = 0): ");
                for (int i = 1; i <= n; i++) {
                    int in = 0;
                    for (int j = 1; j <= n; j++) if (graph[j][i] == 1) in++;
                    if (in == 0) printf("%d ", i);
                }
                printf("\nSink vertices (Outdegree = 0): ");
                for (int i = 1; i <= n; i++) {
                    int out = 0;
                    for (int j = 1; j <= n; j++) if (graph[i][j] == 1) out++;
                    if (out == 0) printf("%d ", i);
                }
                printf("\n");
                break;

            case 5:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
