#include <stdio.h>
#include <stdlib.h>

struct pixel
{
    unsigned char R;
    unsigned char G;
    unsigned char B;
};

typedef struct
{
    int row;
    int col;
} Point;

int intensity(struct pixel p)
{
    return (p.R + p.G + p.B) / 3;
}

int absDiff(int a, int b)
{
    if (a > b)
        return a - b;

    return b - a;
}

void fillRegion(struct pixel **image, int rows, int cols, int startRow, int startCol, int **visited, int tolerance)
{
    Point *queue = malloc(rows * cols * sizeof(Point)); // the queue will act as a list of points to check its neighbors

    int queueFront = 0;
    int queueBack = 0;

    queue[queueBack].row = startRow;
    queue[queueBack].col = startCol;
    queueBack++;

    visited[startRow][startCol] = 1;

    while (queueFront < queueBack)
    {
        Point currentPoint = queue[queueFront]; // copying point from start of queue
        queueFront++; // counting current point as checked and removing from queue

        int currentRow = currentPoint.row;
        int currentCol = currentPoint.col;

        int currentIntensity = intensity(image[currentRow][currentCol]); // intensity of THIS point

        image[currentRow][currentCol].R = 0; // changing color of THIS point to black
        image[currentRow][currentCol].G = 0;
        image[currentRow][currentCol].B = 0;

        int rowOffsets[] = {-1, 1, 0, 0}; // [0] = up, [1] = down, [2] = left, [3] = right
        int colOffsets[] = {0, 0, -1, 1};

        for (int dir = 0; dir < 4; dir++) // checking all 4 directions around this point
        {
            int neighborRow = currentRow + rowOffsets[dir];
            int neighborCol = currentCol + colOffsets[dir];

            if (neighborRow >= 0 &&         // too far up
                neighborRow < rows &&        // too far down
                neighborCol >= 0 &&          // too far left
                neighborCol < cols &&        // too far right
                !visited[neighborRow][neighborCol] // not visited yet
                )
            {
                int neighborIntensity = intensity(image[neighborRow][neighborCol]);

                if (absDiff(currentIntensity, neighborIntensity) <= tolerance) // within user-defined tolerance
                {
                    visited[neighborRow][neighborCol] = 1; // marking as visited

                    queue[queueBack].row = neighborRow;
                    queue[queueBack].col = neighborCol;
                    queueBack++; // adding this neighboring point to queue, so we check its neighbors as well
                }
            }
        }
    }

    free(queue);
}

int main()
{
    char filename[100];

    printf("Enter file name: ");
    scanf("%s", filename);

    int startRow, startCol;

    printf("Enter row and column: ");
    scanf("%d %d", &startRow, &startCol);

    int tolerance;

    printf("Enter mean intensity difference tolerance: ");
    scanf("%d", &tolerance);

    FILE *file = fopen(filename, "r");

    if (file == NULL)
    {
        printf("Cannot open file!\n");
        return 1;
    }

    int rows, cols;

    fscanf(file, "%d %d", &rows, &cols); // first line of file contains number of rows and columns in image

    struct pixel **image = malloc(rows * sizeof(struct pixel *));

    for (int i = 0; i < rows; i++)
    {
        image[i] = malloc(cols * sizeof(struct pixel));
    }

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int r, g, b;

            fscanf(file, "%d:%d:%d", &r, &g, &b);

            image[i][j].R = r; // filling image[][] with the colors from file
            image[i][j].G = g;
            image[i][j].B = b;
        }
    }

    fclose(file);

    int **visited = malloc(rows * sizeof(int *));

    for (int i = 0; i < rows; i++)
    {
        visited[i] = calloc(cols, sizeof(int)); // filling visited[][] with 0's. Nothing is visited yet
    }

    fillRegion(image, rows, cols, startRow, startCol, visited, tolerance);

    file = fopen(filename, "w");

    if (file == NULL)
    {
        printf("Cannot write to file!\n");
        return 1;
    }

    fprintf(file, "%d %d\n", rows, cols);

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            fprintf(file,
                    "%d:%d:%d",
                    image[i][j].R, // writing new colours to same file
                    image[i][j].G,
                    image[i][j].B);

            if (j < cols - 1)
            {
                fprintf(file, " ");
            }
        }

        fprintf(file, "\n");
    }

    fclose(file);

    for (int i = 0; i < rows; i++)
    {
        free(image[i]);
        free(visited[i]);
    }

    free(image);
    free(visited);

    printf("Region filled successfully.\n");

    return 0;
}