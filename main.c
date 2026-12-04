#include <raylib.h>
#include <stdlib.h>
#include <stdio.h>

struct Node
{
    int row, col;
    int g;  // Cost from start
    int h;  // Estimated cost to target
    int f;  // Total estimated cost (g + h)
};

int heuristic(int row, int col, int targetRow, int targetCol)
{
    int rowDifferences = abs(row - targetRow);
    int colDifferences = abs(col - targetCol);

    return rowDifferences + colDifferences;
}

int isValidCell(int row, int col, int obstacles[15][20])
{
    return (col >= 0 && col < 20 && row >= 0 && row < 15 && obstacles[row][col] == 0);
}

int findOpenIndex(struct Node openList[], int openCount, int row, int col)
{
    for (int i = 0; i < openCount; i++)
    {
        if (openList[i].row == row && openList[i].col == col)
        {
            return i;
        }
    }
    return -1;
}

int calculatePath(int startRow, int startCol, int targetRow, int targetCol, int obstacles[15][20],
                  int pathRow[300], int pathCol[300], int closedList[15][20], int *visitedCount,
                  int algorithmMode)
{
    *visitedCount = 0;
    struct Node start;
    start.row = startRow;
    start.col = startCol;
    start.g = 0;
    if(algorithmMode == 0)
        start.h = heuristic(startRow, startCol, targetRow, targetCol);
    else
        start.h = 0;
    start.f = start.g + start.h;
    
    for (int i = 0; i < 15; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            closedList[i][j] = 0;
        }
    }
    
    int parentRow[15][20];
    int parentCol[15][20];
    for (int i = 0; i < 15; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            parentRow[i][j] = -1;
            parentCol[i][j] = -1;
        }
    }
    
    
    struct Node openList[300];
    int openCount = 0;
    openList[openCount] = start;
    openCount++;
    int targetFound = 0;
    
    while (openCount > 0)
    {   
        int minIndex = 0;
        for (int i = 1; i < openCount; i++)
        {
            if((openList[i].f < openList[minIndex].f) || ((openList[i].f == openList[minIndex].f)
                                                      && (openList[i].h < openList[minIndex].h)))
            {
                minIndex = i;
            }
        }
        
        
        struct Node current;
        current = openList[minIndex];
        openList[minIndex] = openList[openCount - 1];
        openCount--;
        (*visitedCount)++;
        closedList[current.row][current.col] = *visitedCount;
        if (current.row == targetRow && current.col == targetCol)
        {
            targetFound = 1;
            break;
        }

        int dRow[4] = {-1, 1, 0, 0};
        int dCol[4] = {0, 0, -1, 1};
        for (int i = 0; i < 4; i++)
        {
            int neighborRow = current.row + dRow[i];
            int neighborCol = current.col + dCol[i];
            if (isValidCell(neighborRow, neighborCol, obstacles)
                && (closedList[neighborRow][neighborCol] == 0))
            {
                struct Node neighbor;
                neighbor.row = neighborRow;
                neighbor.col = neighborCol;
                neighbor.g = current.g + 1;
                if(algorithmMode == 0)
                    neighbor.h = heuristic(neighbor.row, neighbor.col, targetRow, targetCol);
                else
                    neighbor.h = 0;
                neighbor.f = neighbor.g + neighbor.h;
                int index = findOpenIndex(openList, openCount, neighbor.row, neighbor.col);
                if (index == -1)
                {
                    if (openCount < 300)
                    {
                        openList[openCount] = neighbor;
                        openCount++;
                        
                        parentRow[neighbor.row][neighbor.col] = current.row;
                        parentCol[neighbor.row][neighbor.col] = current.col;
                    }
                }
                else if (index != -1)  
                {
                    if (neighbor.g < openList[index].g)
                    {
                        openList[index] = neighbor;
                        parentRow[neighbor.row][neighbor.col] = current.row;
                        parentCol[neighbor.row][neighbor.col] = current.col;
                    }
                }
            }
        }
    }
    int pathLength = 0;
    if (targetFound == 1)
    {
        int row = targetRow;
        int col = targetCol;
        while (row != -1 && col != -1 && pathLength < 300)
        {
            pathRow[pathLength] = row;
            pathCol[pathLength] = col;
            pathLength++;
            
            int previousRow = parentRow[row][col];
            int previousCol = parentCol[row][col];
            row = previousRow;
            col = previousCol;
        }
    }
    return pathLength;
}

int main(void) {
    InitWindow(800, 700, "Robot Navigation Simulator");

    int algorithmMode = 0;
    int robotRow = 3;
    int robotCol = 2;
    
    int targetRow = 10;
    int targetCol = 15;
    
    int obstacles[15][20] = {0};
    int closedList[15][20] = {0};
    int visitedCount = 0;
    int visibleCount = 0;
    float searchTimer = 0.0f;
    
    float searchDelay = 0.15f;
    float moveDelay = 0.3f;

    int pathCalculated = 0;
    int pathRow[300];
    int pathCol[300];
    int pathLength = 0;
    int pathIndex = -1;
    
    float moveTimer = 0.0f;
    int isMoving = 0;
    
    while (!WindowShouldClose())
    { 
        int mapChanged = 0;
        int mouseCol = GetMouseX() / 40;
        int mouseRow = GetMouseY() / 40;
        if(IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            if (IsKeyDown(KEY_LEFT_CONTROL))
            {
                if (mouseRow >= 0 && mouseRow < 15 &&
                    mouseCol >= 0 && mouseCol < 20 &&
                    obstacles[mouseRow][mouseCol] == 0 &&
                    (mouseRow != robotRow || mouseCol != robotCol) &&
                    (mouseRow != targetRow || mouseCol != targetCol))
                {
                    robotRow = mouseRow;
                    robotCol = mouseCol;
                    mapChanged = 1;
                }
                
                
            }
            else if (IsKeyDown(KEY_LEFT_SHIFT))
            {
                if (mouseRow >= 0 && mouseRow < 15 &&
                    mouseCol >= 0 && mouseCol < 20 &&
                    obstacles[mouseRow][mouseCol] == 0 &&
                    (mouseRow != robotRow || mouseCol != robotCol) &&
                    (mouseRow != targetRow || mouseCol != targetCol))
                {
                    targetRow = mouseRow;
                    targetCol = mouseCol;
                    mapChanged = 1;
                }
            }
            else
            {
                if((mouseCol >= 0 && mouseCol < 20 && mouseRow >= 0 && mouseRow <15)
                             && (mouseCol != robotCol || mouseRow != robotRow)
                             && (mouseCol != targetCol || mouseRow != targetRow))
                {
                    if(obstacles[mouseRow][mouseCol] == 0)
                    {
                        obstacles[mouseRow][mouseCol] = 1;
                        mapChanged = 1;
                    }
                }
            }
        }
        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))    
        {
            if((mouseCol >= 0 && mouseCol < 20 && mouseRow >= 0 && mouseRow <15)
                         && (mouseCol != robotCol || mouseRow != robotRow)
                         && (mouseCol != targetCol || mouseRow != targetRow))
            {
                if(obstacles[mouseRow][mouseCol] == 1)
                {
                    obstacles[mouseRow][mouseCol] = 0;
                    mapChanged = 1;
                }
            }
        }
        if (IsKeyPressed(KEY_R))
        {
            robotRow = 3;
            robotCol = 2;
            targetRow = 10;
            targetCol = 15;
            for (int row = 0; row < 15; row++)
            {
                for (int col = 0; col < 20; col++)
                {
                    obstacles[row][col] = 0;
                }
            }
            pathLength = 0;
            pathIndex = -1;
            isMoving = 0;
            moveTimer = 0.0f;
            visitedCount = 0;
            visibleCount = 0;
            searchTimer = 0.0f;
            mapChanged = 0;
            pathCalculated = 0;
            for (int i = 0; i < 15; i++)
            {
                for (int j = 0; j < 20; j++)
                {
                    closedList[i][j] = 0;
                }
            }
        }
        if (IsKeyPressed(KEY_G))
        {
            for (int i = 0; i < 15; i++)
            {
                for (int j = 0; j < 20; j++)
                {
                    obstacles[i][j] = GetRandomValue(0, 99);
                    if(obstacles[i][j] < 20 && (i != targetRow || j != targetCol) &&
                                               (i != robotRow || j != robotCol))
                        obstacles[i][j] = 1;
                    else
                        obstacles[i][j] = 0;
                }
            }
            mapChanged = 1;
        }

        if (IsKeyPressed(KEY_Q)) {break;}
        if (IsKeyPressed(KEY_A)) {algorithmMode = 0; mapChanged = 1;}
        if (IsKeyPressed(KEY_D)) {algorithmMode = 1; mapChanged = 1;}
        if(mapChanged)
        {
            pathLength = calculatePath(robotRow, robotCol, targetRow, targetCol, obstacles,
                                       pathRow, pathCol, closedList, &visitedCount, algorithmMode);

            pathIndex = pathLength - 2;
            isMoving = 0;
            moveTimer = 0.0f;
            visibleCount = 0;
            searchTimer = 0.0f;
            pathCalculated = 1;
        }
        
        if (IsKeyPressed(KEY_ENTER))
        {
            pathLength = calculatePath(robotRow, robotCol, targetRow, targetCol, obstacles,
                                       pathRow, pathCol, closedList, &visitedCount, algorithmMode);
            
            pathIndex = pathLength - 2;
            isMoving = 0;
            moveTimer = 0.0f;
            visibleCount = 0;
            searchTimer = 0.0f;
            pathCalculated = 1;
        }
        
        if (IsKeyPressed(KEY_SPACE) && pathIndex >= 0 && visibleCount >= visitedCount) 
        {
            isMoving = !isMoving;
        }
        
        if (IsKeyPressed(KEY_UP))
        {
            searchDelay -= 0.01f;
            if (searchDelay < 0.01f)
                searchDelay = 0.01f;
        }
        if (IsKeyPressed(KEY_DOWN))
        {
            searchDelay += 0.01f;
            if (searchDelay > 0.30f)
                searchDelay = 0.30f;
        }
        if (IsKeyPressed(KEY_RIGHT))
        {
            moveDelay -= 0.05f;
            if (moveDelay < 0.05f)
                moveDelay = 0.05f;
        }
        if (IsKeyPressed(KEY_LEFT))
        {
            moveDelay += 0.05f;
            if (moveDelay > 1.0f)
                moveDelay = 1.0f;
        }
        
        if (isMoving) {moveTimer += GetFrameTime();}
        
        if (moveTimer >= moveDelay && pathIndex >= 0 && isMoving)
        {
            robotRow = pathRow[pathIndex];
            robotCol = pathCol[pathIndex];
            pathIndex--;
            if (pathIndex < 0) {isMoving = 0;}

            moveTimer = 0.0f;
        }
        if (visibleCount < visitedCount)
        {   
            searchTimer += GetFrameTime();
            if (searchTimer >= searchDelay)
            {
                visibleCount++;
                searchTimer = 0.0f;
            }
        }
    
        
        BeginDrawing();
        ClearBackground(RAYWHITE);
        
        for (int row = 0; row < 15; row++)
        {
            for (int col = 0; col < 20; col++)
            {
                if (closedList[row][col] > 0 && closedList[row][col] <= visibleCount)
                {
                    DrawRectangle(col * 40, row * 40, 40, 40, ORANGE);
                }
            }
        }
        
        if (pathCalculated == 1 && visibleCount >= visitedCount)
        {
            for (int i = 0; i < pathLength; i++)
            {
                int row = pathRow[i];
                int col = pathCol[i];
                
                if ((row == robotRow && col == robotCol) || (row == targetRow && col == targetCol))
                {
                    continue;
                }
                DrawRectangle(col * 40, row * 40, 40, 40, GREEN);
            }  
        }
        
        
        for (int row = 0; row < 15; row++)
        {
            for (int col = 0; col < 20; col++)
            {
                if (obstacles[row][col] == 1)
                {
                    DrawRectangle(col * 40, row * 40, 40, 40, BLACK);
                }
            }
        }    
        
        DrawRectangle(robotCol * 40, robotRow * 40, 40, 40, BLUE);
        DrawRectangle(targetCol * 40, targetRow * 40, 40, 40, RED);
        
        for (int row = 0; row < 600/40; row++)
        {
            for (int col = 0; col < 800/40; col++)
            {
                DrawRectangleLines(col*40, row*40, 40, 40, LIGHTGRAY);
            }
        }
        
        
        DrawText("SPACE: Start/Pause", 10, 610, 16, BLACK);
        DrawText("ENTER: Recalculate", 10, 630, 16, BLACK);
        DrawText("R: Reset", 200, 610, 16, BLACK);
        DrawText("Q: Exit", 300, 610, 16, BLACK);
        DrawText("Click: Put obstacles", 200, 630, 16, BLACK);
        DrawText("CTRL + Click: Move robot", 400, 610, 16, BLACK);
        DrawText("SHIFT + Click: Move target", 400, 630, 16, BLACK);
        
        const char *status = "READY";

        if (robotRow == targetRow && robotCol == targetCol)
            status = "TARGET REACHED";
        else if (pathCalculated && pathLength == 0)
            status = "NO PATH";
        else if (isMoving)
            status = "MOVING";
        else if (pathCalculated && pathIndex >= 0)
            status = "PAUSED";

        DrawText(TextFormat("STATUS: %s", status), 10, 650, 16, BLACK);
        if (pathCalculated && pathLength > 0)
        {
            DrawText(
                TextFormat("PATH: %d steps", pathLength - 1),
                10, 670, 16, BLACK);
        }
        DrawText(TextFormat("Search delay: %.2f s", searchDelay), 400, 650, 16, BLACK);
        DrawText(TextFormat("Robot delay: %.2f s", moveDelay), 600, 650, 16, BLACK);
        DrawText(TextFormat("VISITED: %d", visitedCount), 400, 670, 16, BLACK);
        if (algorithmMode == 0) DrawText("ALGORITHM: A*", 200, 670, 16, BLACK);
        else DrawText("ALGORITHM: Dijkstra", 200, 670, 16, BLACK);

        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}