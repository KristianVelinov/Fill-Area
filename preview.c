#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct pixel
{
    unsigned char R;
    unsigned char G;
    unsigned char B;
};

void write_u16(FILE *f, unsigned short v)
{
    fputc(v & 0xFF, f);
    fputc((v >> 8) & 0xFF, f);
}

void write_u32(FILE *f, unsigned int v)
{
    fputc(v & 0xFF, f);
    fputc((v >> 8) & 0xFF, f);
    fputc((v >> 16) & 0xFF, f);
    fputc((v >> 24) & 0xFF, f);
}

void write_bmp(const char *filename, struct pixel **image, int rows, int cols, int scale)
{
    int out_cols = cols * scale;
    int out_rows = rows * scale;

    int row_size = (out_cols * 3 + 3) & ~3; // each BMP row is padded to a multiple of 4 bytes
    int pixel_data_size = row_size * out_rows;
    int file_size = 14 + 40 + pixel_data_size;

    FILE *f = fopen(filename, "wb");

    if (f == NULL)
    {
        printf("Cannot write BMP file!\n");
        return;
    }

    // BMP file header (14 bytes)
    fputc('B', f);
    fputc('M', f);
    write_u32(f, file_size);
    write_u16(f, 0);  // reserved
    write_u16(f, 0);  // reserved
    write_u32(f, 54); // offset to pixel data (14 + 40)

    // DIB header / BITMAPINFOHEADER (40 bytes)
    write_u32(f, 40);       // header size
    write_u32(f, out_cols); // image width
    write_u32(f, out_rows); // image height (positive = bottom-up storage)
    write_u16(f, 1);        // color planes
    write_u16(f, 24);       // bits per pixel (24-bit RGB, no alpha)
    write_u32(f, 0);        // no compression
    write_u32(f, pixel_data_size);
    write_u32(f, 2835); // x pixels per meter (~72 DPI)
    write_u32(f, 2835); // y pixels per meter
    write_u32(f, 0);    // colors in table
    write_u32(f, 0);    // important colors

    // Pixel data
    // BMP stores rows bottom-up and channels in BGR order
    int padding = row_size - out_cols * 3;
    unsigned char pad[3] = {0, 0, 0};

    for (int i = rows - 1; i >= 0; i--)         // rows bottom-up
    {
        for (int si = 0; si < scale; si++)        // repeat each source row `scale` times
        {
            for (int j = 0; j < cols; j++)        // columns left-right
            {
                for (int sj = 0; sj < scale; sj++) // repeat each source pixel `scale` times
                {
                    fputc(image[i][j].B, f); // BGR order
                    fputc(image[i][j].G, f);
                    fputc(image[i][j].R, f);
                }
            }

            fwrite(pad, 1, padding, f); // row padding
        }
    }

    fclose(f);
}

int main()
{
    char input_filename[256];

    printf("Enter input file name: ");
    scanf("%255s", input_filename);

    int scale;

    printf("Enter scale factor (1 = original size, 10 = each pixel becomes 10x10, etc.): ");
    scanf("%d", &scale);

    if (scale < 1)
    {
        printf("Scale must be at least 1. Defaulting to 1.\n");
        scale = 1;
    }

    FILE *file = fopen(input_filename, "r");

    if (file == NULL)
    {
        printf("Cannot open file!\n");
        return 1;
    }

    int rows, cols;

    fscanf(file, "%d %d", &rows, &cols);

    struct pixel **image = malloc(rows * sizeof(struct pixel *));

    for (int i = 0; i < rows; i++)
        image[i] = malloc(cols * sizeof(struct pixel));

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int r, g, b;

            fscanf(file, "%d:%d:%d", &r, &g, &b);

            image[i][j].R = r;
            image[i][j].G = g;
            image[i][j].B = b;
        }
    }

    fclose(file);

    // Build output filename: same name as input but with .bmp extension
    char output_filename[256];
    strncpy(output_filename, input_filename, 255);

    char *dot = strrchr(output_filename, '.');

    if (dot != NULL)
        strcpy(dot, ".bmp");
    else
        strncat(output_filename, ".bmp", 255 - strlen(output_filename));

    write_bmp(output_filename, image, rows, cols, scale);

    printf("Saved %dx%d image (scale %dx) as: %s\n", cols, rows, scale, output_filename);

    for (int i = 0; i < rows; i++)
        free(image[i]);

    free(image);

    return 0;
}