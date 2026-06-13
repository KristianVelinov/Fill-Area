# Image Region Fill (C)

A C program that performs a **flood fill** on a custom pixel image format, blackening a connected region of similar-intensity pixels starting from a user-specified coordinate.

This project also includes an extended version where the **tolerance is user-defined**, allowing adjustable sensitivity of the flood-fill operation.

---

## Assignment Overview

The program must:

1. Read an image file from a path entered in the console
2. Read a starting pixel coordinate (row, column) from the console
3. Load the image into a 2D array of `pixel` structs
4. Flood-fill the connected region containing that pixel, painting it black `(0, 0, 0)`
5. Write the modified image back to the same file

---

## Extended Version (User-Defined Tolerance)

In addition to the required implementation, a second version of the program allows the user to input a **custom intensity tolerance**.

Instead of being fixed, the condition becomes:

```
|intensity(current) - intensity(neighbour)| <= tolerance
```

This allows fine control over how aggressively the fill expands:

* **Low tolerance (e.g. 1):**
  Follows very tight intensity changes and can “snake” around fine details and noise.

* **Higher tolerance (e.g. 5):**
  Produces broader, smoother filled regions by ignoring small intensity variations.

---

## File Format

The image file uses a plain-text format:

```
ROWS COLS
R:G:B R:G:B R:G:B ...
R:G:B R:G:B R:G:B ...
...
```

* The first line contains the number of rows and columns, space-separated
* Each subsequent line contains one row of pixels
* Each pixel is written as `R:G:B` where R, G, B are integers in `[0, 255]`
* Pixels within a row are separated by spaces

**Example — 2×4 image:**

```
2 4
20:20:200 15:180:10 22:21:200 22:20:201
20:20:26 16:22:42 21:25:25 20:19:41
```

---

## Region Definition

A region is defined as a set of pixels connected **horizontally or vertically** whose **mean colour intensities** differ by at most a fixed tolerance.

Mean intensity of a pixel is calculated as:

```
intensity = (R + G + B) / 3
```

Two adjacent pixels belong to the same region if:

```
|intensity(current) - intensity(neighbour)| <= tolerance
```

---

## How It Works

The flood fill is implemented using an **iterative BFS (Breadth-First Search)** with an explicit queue, avoiding recursion limits on large images.

For each pixel dequeued:

1. Its colour is set to `0:0:0` (black)
2. All four neighbours (up, down, left, right) are checked
3. Unvisited neighbours within tolerance are added to the queue

A separate `visited[][]` array ensures each pixel is processed at most once.

---

## Usage

### Compile

```bash
gcc -o fill fill.c
```

### Run

```bash
./fill
```

The program will prompt for:

```
Enter file name: image.txt
Enter row and column: 1 0
Enter tolerance (only in 'tolerance' version): 5
```

---

## Before / After Example (BMP Visualization)

To demonstrate the effect of different tolerances, the same image is processed with different thresholds.

### Original Image (Before)

![Image](big_original.bmp)

---

### After Flood Fill (Tolerance = 1, row = 0, column = 0)

![Image](big.bmp)

---

### After Flood Fill (Tolerance = 3, row = 99, column = 99)

![Image](big_after.bmp)

---

### Effect of Different Tolerances

* **Tolerance = 1**
  The fill follows very strict intensity similarity.
  It can **snake around fine irregularities and small noise variations**, producing highly detailed and constrained regions.

* **Tolerance = 5**
  The fill is more permissive and merges nearby similar tones.
  This results in a **larger, smoother, more aggressive filled region**.

---

## Included Example Files

| File                | Size             | Description                                                |
| ------------------- | ---------------- |  ----------------------------------------------------------|
| `smol.txt`          | 2×4 pixels       | The exact example from the assignment                      |
| `big.txt`           | 100×100 pixels   | Larger image for testing flood fill across a wider region  |
| `4k.txt`            | 2160x3840 pixels | High-resolution image for performance testing              |

---

### Preview Utility (TXT to BMP Converter)

The repository also includes a separate utility:

```
preview.c
```

This program converts the custom text-based image format used by the flood-fill program into a standard BMP image for easy visualization.

Since the assignment image format stores pixels as plain text, small images can be difficult to inspect directly. `preview.c` generates a BMP file and allows the image to be enlarged using an integer scaling factor.

### Features

* Reads the same custom image format used by the flood-fill program
* Exports a standard `.bmp` image
* Supports arbitrary integer scaling factors (`1`, `2`, `3`, `4`, ...)
* Makes small test images easier to inspect visually

### Example

Input image:

```
100 × 100 pixels
```

Scale factor:

```
4
```

Output BMP:

```
400 × 400 pixels
```

Each source pixel is expanded into a `4 × 4` block in the resulting image, preserving the original colours while making details easier to see.

### Usage

Compile:

```bash
gcc -o preview preview.c
```

Run:

```bash
./preview
```

Example interaction:

```
Enter file name: big.txt
Enter scale factor: 4
Enter output BMP name: big.bmp
```

The generated BMP files were used to create the visual examples shown in this README.


---

## Assumptions & Notes

* Coordinates are **0-indexed** (first pixel is row `0`, column `0`)
* The file is overwritten after processing — make a backup if needed
* Pixel values must be integers in `[0, 255]`
* The original assignment implies tolerance ≈ 1, but this project generalizes it for flexibility