#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 50
#define SIZE (MAX * MAX)

char maze[MAX][MAX];
int visited[MAX][MAX];
int path[MAX][MAX];

int rows = 0, cols = 0;
int startX, startY;
int endX, endY;
int mazeReady = 0;          // 1 when a maze is loaded in memory

/* ---------------------------------------------------------
   Helper: read an integer safely (rejects letters etc.)
--------------------------------------------------------- */
int readInt(int *value)
{
    if (scanf("%d", value) != 1)
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);   // clear bad input
        return 0;
    }
    return 1;
}

/* ---------------------------------------------------------
   Check four directions (North, South, East, West)
--------------------------------------------------------- */
void check_wasd(int x, int y, int dir[])
{
    dir[0] = (x > 0 &&
             (maze[x-1][y] == '.' || maze[x-1][y] == 'E') &&
             !visited[x-1][y]);

    dir[1] = (x < rows-1 &&
             (maze[x+1][y] == '.' || maze[x+1][y] == 'E') &&
             !visited[x+1][y]);

    dir[2] = (y < cols-1 &&
             (maze[x][y+1] == '.' || maze[x][y+1] == 'E') &&
             !visited[x][y+1]);

    dir[3] = (y > 0 &&
             (maze[x][y-1] == '.' || maze[x][y-1] == 'E') &&
             !visited[x][y-1]);
}

/* ---------------------------------------------------------
   DFS Algorithm (recursive, with backtracking)
--------------------------------------------------------- */
int dfs(int x, int y)
{
    visited[x][y] = 1;
    path[x][y] = 1;

    if (x == endX && y == endY)
        return 1;

    int dir[4];
    check_wasd(x, y, dir);

    if (dir[0] && dfs(x-1, y)) return 1;   // North
    if (dir[1] && dfs(x+1, y)) return 1;   // South
    if (dir[2] && dfs(x, y+1)) return 1;   // East
    if (dir[3] && dfs(x, y-1)) return 1;   // West

    path[x][y] = 0;                        // Backtracking
    return 0;
}

/* ---------------------------------------------------------
   BFS Algorithm (queue + parent arrays)
--------------------------------------------------------- */
int bfs(int sx, int sy)
{
    int qx[SIZE], qy[SIZE];
    int front = 0, rear = 0;

    int parentX[MAX][MAX];
    int parentY[MAX][MAX];

    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, 1, -1};

    visited[sx][sy] = 1;
    qx[rear] = sx;
    qy[rear] = sy;
    rear++;

    while (front < rear)
    {
        int x = qx[front];
        int y = qy[front];
        front++;

        if (x == endX && y == endY)
        {
            int cx = endX, cy = endY;

            while (cx != sx || cy != sy)       // reconstruct shortest path
            {
                path[cx][cy] = 1;
                int px = parentX[cx][cy];
                int py = parentY[cx][cy];
                cx = px;
                cy = py;
            }
            path[sx][sy] = 1;
            return 1;
        }

        int dir[4];
        check_wasd(x, y, dir);

        for (int i = 0; i < 4; i++)
        {
            if (dir[i])
            {
                int nx = x + dx[i];
                int ny = y + dy[i];

                visited[nx][ny] = 1;
                parentX[nx][ny] = x;
                parentY[nx][ny] = y;

                qx[rear] = nx;
                qy[rear] = ny;
                rear++;
            }
        }
    }
    return 0;
}

/* ---------------------------------------------------------
   Reset visited and path arrays
--------------------------------------------------------- */
void resetArrays()
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
        {
            visited[i][j] = 0;
            path[i][j] = 0;
        }
}

/* Count visited (explored) cells */
int countVisited()
{
    int count = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (visited[i][j]) count++;
    return count;
}

/* Count moves in the selected path */
int countPath()
{
    int count = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (path[i][j] == 1) count++;
    return count - 1;
}

/* ---------------------------------------------------------
   Display the maze (plain)
--------------------------------------------------------- */
void displayPlainMaze()
{
    printf("\n    ");
    for (int j = 0; j < cols; j++) printf("%2d ", j + 1);
    printf("\n");

    for (int i = 0; i < rows; i++)
    {
        printf("%2d  ", i + 1);
        for (int j = 0; j < cols; j++)
            printf("%c  ", maze[i][j]);
        printf("\n");
    }
}

/* Display the maze with the solved path (*) */
void displaySolvedMaze()
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (maze[i][j] == 'S' || maze[i][j] == 'E')
                printf("%c ", maze[i][j]);
            else if (path[i][j] == 1)
                printf("* ");
            else
                printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

/* ---------------------------------------------------------
   Check that a maze is loaded
--------------------------------------------------------- */
int requireMaze()
{
    if (!mazeReady)
    {
        printf("\n[!] No maze available. Use option 1 or 7 first.\n");
        return 0;
    }
    return 1;
}

/* ---------------------------------------------------------
   1. Generate a new random maze
--------------------------------------------------------- */
void generateMaze()
{
    int r, c, density = 30;

    printf("Enter rows (2-%d): ", MAX);
    if (!readInt(&r)) { printf("Invalid input!\n"); return; }
    printf("Enter columns (2-%d): ", MAX);
    if (!readInt(&c)) { printf("Invalid input!\n"); return; }

    if (r < 2 || r > MAX || c < 2 || c > MAX)
    {
        printf("Invalid maze dimensions!\n");
        return;
    }

    rows = r;
    cols = c;

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            maze[i][j] = (rand() % 100 < density) ? '#' : '.';

    startX = 0;        startY = 0;
    endX = rows - 1;   endY = cols - 1;
    maze[startX][startY] = 'S';
    maze[endX][endY] = 'E';

    mazeReady = 1;
    printf("\nNew %d x %d maze generated successfully!\n", rows, cols);
    displayPlainMaze();
}

/* ---------------------------------------------------------
   2. Solve with DFS
--------------------------------------------------------- */
void solveDFS()
{
    if (!requireMaze()) return;

    printf("\n========== DFS RESULT ==========\n");
    resetArrays();

    if (dfs(startX, startY))
    {
        printf("DFS: Path Found!\n");
        displaySolvedMaze();
        printf("DFS Path Length : %d moves\n", countPath());
        printf("Cells Explored  : %d\n", countVisited());
    }
    else
    {
        printf("DFS: No Path Found!\n");
        printf("Cells Explored  : %d\n", countVisited());
    }
}

/* ---------------------------------------------------------
   3. Solve with BFS
--------------------------------------------------------- */
void solveBFS()
{
    if (!requireMaze()) return;

    printf("\n========== BFS RESULT ==========\n");
    resetArrays();

    if (bfs(startX, startY))
    {
        printf("BFS: Shortest Path Found!\n");
        displaySolvedMaze();
        printf("BFS Shortest Path Length : %d moves\n", countPath());
        printf("Cells Explored           : %d\n", countVisited());
    }
    else
    {
        printf("BFS: No Path Found!\n");
        printf("Cells Explored : %d\n", countVisited());
    }
}

/* ---------------------------------------------------------
   4. Compare DFS vs BFS
--------------------------------------------------------- */
void compareDFSBFS()
{
    if (!requireMaze()) return;

    int dfsFound, bfsFound;
    int dfsLen = 0, bfsLen = 0;
    int dfsExp, bfsExp;

    resetArrays();
    dfsFound = dfs(startX, startY);
    dfsExp = countVisited();
    if (dfsFound) dfsLen = countPath();

    resetArrays();
    bfsFound = bfs(startX, startY);
    bfsExp = countVisited();
    if (bfsFound) bfsLen = countPath();

    printf("\n========== DFS vs BFS COMPARISON ==========\n");
    printf("%-22s %-12s %-12s\n", "Criteria", "DFS", "BFS");
    printf("--------------------------------------------\n");
    printf("%-22s %-12s %-12s\n", "Path found",
           dfsFound ? "Yes" : "No", bfsFound ? "Yes" : "No");

    if (dfsFound && bfsFound)
    {
        printf("%-22s %-12d %-12d\n", "Path length (moves)", dfsLen, bfsLen);
        printf("%-22s %-12d %-12d\n", "Cells explored", dfsExp, bfsExp);
        printf("--------------------------------------------\n");

        if (bfsLen < dfsLen)
            printf("Result: BFS found a shorter path (by %d moves).\n", dfsLen - bfsLen);
        else
            printf("Result: Both algorithms found paths of equal length.\n");
    }
    else
    {
        printf("%-22s %-12d %-12d\n", "Cells explored", dfsExp, bfsExp);
        printf("--------------------------------------------\n");
        printf("Result: The maze has no path from S to E.\n");
    }
}

/* ---------------------------------------------------------
   5. Check solvability
--------------------------------------------------------- */
void checkSolvability()
{
    if (!requireMaze()) return;

    resetArrays();
    if (bfs(startX, startY))
        printf("\nThe maze is SOLVABLE. A path exists from S to E.\n");
    else
        printf("\nThe maze is NOT solvable. No path exists from S to E.\n");
}

/* ---------------------------------------------------------
   6. Display maze
--------------------------------------------------------- */
void displayMenuMaze()
{
    if (!requireMaze()) return;
    printf("\nCurrent Maze (%d x %d):", rows, cols);
    displayPlainMaze();
}

/* ---------------------------------------------------------
   7. Create custom maze (user enters every cell)
--------------------------------------------------------- */
void createCustomMaze()
{
    int r, c;

    printf("Enter rows (1-%d): ", MAX);
    if (!readInt(&r)) { printf("Invalid input!\n"); return; }
    printf("Enter columns (1-%d): ", MAX);
    if (!readInt(&c)) { printf("Invalid input!\n"); return; }

    if (r < 1 || r > MAX || c < 1 || c > MAX)
    {
        printf("Invalid maze dimensions!\n");
        return;
    }

    char temp[MAX][MAX];
    int sc = 0, ec = 0, sx = 0, sy = 0, ex = 0, ey = 0;

    printf("\nEnter maze (S, E, ., #):\n");

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            scanf(" %c", &temp[i][j]);

            if (temp[i][j] == 'S')      { sx = i; sy = j; sc++; }
            else if (temp[i][j] == 'E') { ex = i; ey = j; ec++; }
            else if (temp[i][j] != '.' && temp[i][j] != '#')
            {
                printf("Invalid maze character! Maze not saved.\n");
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF);
                return;
            }
        }
    }

    if (sc != 1 || ec != 1)
    {
        printf("Maze must contain exactly one S and one E! Maze not saved.\n");
        return;
    }

    rows = r;
    cols = c;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            maze[i][j] = temp[i][j];

    startX = sx; startY = sy;
    endX = ex;   endY = ey;
    mazeReady = 1;

    printf("\nCustom maze created successfully!\n");
    displayPlainMaze();
}

/* ---------------------------------------------------------
   8. Block (wall) a cell
--------------------------------------------------------- */
void blockCell()
{
    if (!requireMaze()) return;

    int r, c;
    displayPlainMaze();

    printf("\nEnter row and column of the cell to block: ");
    if (!readInt(&r) || !readInt(&c))
    {
        printf("Invalid input!\n");
        return;
    }

    if (r < 1 || r > rows || c < 1 || c > cols)
    {
        printf("Cell is outside the maze!\n");
        return;
    }

    r--; c--;

    if (maze[r][c] == 'S' || maze[r][c] == 'E')
    {
        printf("You cannot block the Start (S) or End (E) cell!\n");
        return;
    }

    if (maze[r][c] == '#')
    {
        printf("That cell is already a wall.\n");
        return;
    }

    maze[r][c] = '#';
    printf("Cell (%d, %d) is now a wall.\n", r + 1, c + 1);
    displayPlainMaze();
}

/* ---------------------------------------------------------
   Menu
--------------------------------------------------------- */
void showMenu()
{
    printf("\n=========== MAZE SOLVER MENU ===========\n");
    printf(" 1. Generate New Maze\n");
    printf(" 2. Solve with DFS\n");
    printf(" 3. Solve with BFS\n");
    printf(" 4. Compare DFS vs BFS\n");
    printf(" 5. Check Solvability\n");
    printf(" 6. Display Maze\n");
    printf(" 7. Create Custom Maze\n");
    printf(" 8. Block a Cell (Wall)\n");
    printf(" 9. Exit\n");
    printf("========================================\n");
    printf("Enter your choice: ");
}

int main()
{
    int choice;
    srand((unsigned)time(NULL));

    printf("===== MAZE SOLVER USING DFS AND BFS =====\n");

    while (1)
    {
        showMenu();

        if (!readInt(&choice))
        {
            if (feof(stdin)) return 0;     // input ended
            printf("\n[!] Invalid input! Please enter a number from 1 to 9.\n");
            continue;
        }

        switch (choice)
        {
            case 1: generateMaze();     break;
            case 2: solveDFS();         break;
            case 3: solveBFS();         break;
            case 4: compareDFSBFS();    break;
            case 5: checkSolvability(); break;
            case 6: displayMenuMaze();  break;
            case 7: createCustomMaze(); break;
            case 8: blockCell();        break;
            case 9:
                printf("\nExiting program. Goodbye!\n");
                return 0;
            default:
                printf("\n[!] Invalid choice! Please enter a number from 1 to 9.\n");
        }
    }
}
    