# CoursePath — Course Prerequisite & Schedule Validator

CoursePath is a lightweight course-planning tool that checks whether a set of courses can be completed when prerequisite dependencies are present. Enter courses and prerequisite rules, run the feasibility check, and see a valid completion order when one exists—or identify dependencies blocked by a cycle.

The repository includes an interactive browser-based visualizer and a C implementation of the same core feasibility check.

## What it does

- Configure the number of courses and add, edit, or remove prerequisite pairs.
- Use built-in examples for linear dependencies, circular dependencies, no prerequisites, and a more complex valid schedule.
- Check whether all courses can be completed.
- Generate a valid course order when the dependency graph is acyclic.
- Detect circular dependencies that prevent completion.
- Explore an interactive SVG dependency graph with course relationships and hover details.
- View summary indicators for course count, prerequisite rules, and schedule feasibility.

## How prerequisite rules work

A prerequisite pair is written as:

`[course, prerequisite]`

For example, `[2, 0]` means **Course 0 must be completed before Course 2**.

A valid schedule exists when the directed prerequisite graph contains no cycle. CoursePath uses **Kahn’s Algorithm (BFS-based topological sorting)**:

1. Build a directed graph from prerequisite to dependent course.
2. Calculate the incoming-edge count (in-degree) for every course.
3. Add courses with in-degree zero to a queue.
4. Repeatedly remove a course from the queue and reduce the in-degree of its dependent courses.
5. Add newly unlocked courses to the queue.
6. If every course is processed, a valid completion order exists. Otherwise, a dependency cycle blocks completion.

## Browser visualizer

Open the interactive version:

1. Clone or download this repository.
2. Open `index.html` in a modern web browser.
3. Enter the number of courses and configure prerequisite pairs, or choose one of the presets.
4. Select **Check Feasibility** to view the result and dependency graph.

No build step or backend server is required. The page loads Tailwind CSS and Google Fonts from CDNs, so an internet connection is needed for those external styling resources.

## C implementation

The `course_schedule.c` file provides a console-based implementation using an adjacency-list representation and Kahn’s BFS topological sort.

### Compile and run

With GCC installed:

```bash
gcc course_schedule.c -o course_schedule
./course_schedule
```

On Windows:

```bash
gcc course_schedule.c -o course_schedule.exe
course_schedule.exe
```

### Example input

```text
Enter number of courses: 4
Enter number of prerequisite pairs: 4
Enter prerequisite pairs (course prerequisite):
1 0
2 0
3 1
3 2
```

The program reports whether all courses can be completed. Course numbers are zero-indexed, and each input pair is entered as:

`course prerequisite`

## Complexity

Let **V** be the number of courses and **E** be the number of prerequisite relationships.

| Operation | Complexity |
| --- | --- |
| Build adjacency list and in-degrees | O(V + E) |
| Kahn’s topological sort | O(V + E) |
| Overall time complexity | **O(V + E)** |
| Graph and queue space | **O(V + E)** |

The browser visualizer limits the interactive graph rendering to 25 courses to keep the diagram readable. The feasibility analysis supports up to 2,000 courses and 5,000 prerequisite pairs in its configured limits.

## Repository structure

```text
coursepath/
├── index.html          # Interactive browser visualizer
├── course_schedule.c   # C implementation of course feasibility checking
└── README.md           # Project documentation
```

## Tech used

- **C** — console implementation of the graph algorithm.
- **HTML, CSS, JavaScript** — interactive browser application.
- **SVG** — dependency graph visualization.
- **Tailwind CSS** — browser interface styling (loaded via CDN).

## Learning outcomes

This project demonstrates directed graphs, adjacency lists, in-degree tracking, queues, breadth-first search, topological sorting, and cycle detection through a practical course-planning problem.

## Author

**Rabia Saya**

- GitHub: [@Rabia960](https://github.com/Rabia960)
- Repository: [CoursePath](https://github.com/Rabia960/coursepath)
