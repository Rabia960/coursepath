#include <stdio.h>

#define MAX_COURSES 2000
#define MAX_EDGES 5000

int head[MAX_COURSES];
int to[MAX_EDGES];
int next[MAX_EDGES];
int indegree[MAX_COURSES];

int canFinish(int numCourses, int prerequisites[][2], int m)
{
    int i;

    // Initialize adjacency list
    for (i = 0; i < numCourses; i++)
    {
        head[i] = -1;
        indegree[i] = 0;
    }

    // Construct directed graph
    for (i = 0; i < m; i++)
    {
        int course = prerequisites[i][0];
        int prerequisite = prerequisites[i][1];

        to[i] = course;
        next[i] = head[prerequisite];
        head[prerequisite] = i;

        indegree[course]++;
    }

    // Initialize queue
    int queue[MAX_COURSES];
    int front = 0, rear = 0;

    // Add courses having no prerequisites
    for (i = 0; i < numCourses; i++)
    {
        if (indegree[i] == 0)
        {
            queue[rear++] = i;
        }
    }

    int completed = 0;

    // BFS (Kahn's Algorithm)
    while (front < rear)
    {
        int current = queue[front++];
        completed++;

        // Visit neighbouring courses
        for (int j = head[current]; j != -1; j = next[j])
        {
            int neighbour = to[j];

            indegree[neighbour]--;

            if (indegree[neighbour] == 0)
            {
                queue[rear++] = neighbour;
            }
        }
    }

    // Check whether all courses are completed
    return completed == numCourses;
}

int main()
{
    int numCourses, m;
    int prerequisites[MAX_EDGES][2];

    printf("Enter number of courses: ");
    scanf("%d", &numCourses);

    printf("Enter number of prerequisite pairs: ");
    scanf("%d", &m);

    printf("Enter prerequisite pairs (course prerequisite):\n");

    for (int i = 0; i < m; i++)
    {
        scanf("%d %d",
              &prerequisites[i][0],
              &prerequisites[i][1]);
    }

    if (canFinish(numCourses, prerequisites, m))
    {
        printf("\nOutput: true\n");
        printf("All courses can be completed.\n");
    }
    else
    {
        printf("\nOutput: false\n");
        printf("Circular dependency detected.\n");
    }

    return 0;
}
