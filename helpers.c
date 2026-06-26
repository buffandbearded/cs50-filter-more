#include "helpers.h"
#include "math.h"

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            RGBTRIPLE *px = &image[i][j];

            // Average the three channels — equal R/G/B produces a gray shade
            int avg = round((px->rgbtRed + px->rgbtGreen + px->rgbtBlue) / 3.0);

            px->rgbtRed = avg;
            px->rgbtGreen = avg;
            px->rgbtBlue = avg;
        }
    }
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        // Only go halfway, swapping past the midpoint would undo the work
        for (int j = 0; j < width / 2; j++)
        {
            RGBTRIPLE tmp = image[i][j];
            image[i][j] = image[i][width - 1 - j];
            image[i][width - 1 - j] = tmp;
        }
    }
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    // Read from the copy, write to image. Modifying in place corrupts neighboring averages
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
        for (int j = 0; j < width; j++)
            copy[i][j] = image[i][j];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int sumR = 0, sumG = 0, sumB = 0, count = 0;

            for (int di = -1; di <= 1; di++)
            {
                for (int dj = -1; dj <= 1; dj++)
                {
                    int ni = i + di, nj = j + dj;

                    // Skip neighbors outside the image bounds
                    if (ni < 0 || ni >= height || nj < 0 || nj >= width)
                        continue;

                    sumR += copy[ni][nj].rgbtRed;
                    sumG += copy[ni][nj].rgbtGreen;
                    sumB += copy[ni][nj].rgbtBlue;
                    count++;
                }
            }

            image[i][j].rgbtRed = round((float) sumR / count);
            image[i][j].rgbtGreen = round((float) sumG / count);
            image[i][j].rgbtBlue = round((float) sumB / count);
        }
    }
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
        for (int j = 0; j < width; j++)
            copy[i][j] = image[i][j];

    // Gx catches horizontal edges, Gy catches vertical ones
    int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int gxR = 0, gxG = 0, gxB = 0;
            int gyR = 0, gyG = 0, gyB = 0;

            for (int di = -1; di <= 1; di++)
            {
                for (int dj = -1; dj <= 1; dj++)
                {
                    int ni = i + di, nj = j + dj;

                    // Out of bounds pixels are treated as black (0), so just skip them
                    if (ni < 0 || ni >= height || nj < 0 || nj >= width)
                        continue;

                    int r = copy[ni][nj].rgbtRed;
                    int g = copy[ni][nj].rgbtGreen;
                    int b = copy[ni][nj].rgbtBlue;

                    // di+1 and dj+1 shift the -1..1 loop range into 0..2 kernel indices
                    int kx = Gx[di + 1][dj + 1];
                    int ky = Gy[di + 1][dj + 1];

                    gxR += r * kx;
                    gyR += r * ky;
                    gxG += g * kx;
                    gyG += g * ky;
                    gxB += b * kx;
                    gyB += b * ky;
                }
            }

            // Combine Gx and Gy per channel, then cap at 255
            int r = round(sqrt(gxR * gxR + gyR * gyR));
            int g = round(sqrt(gxG * gxG + gyG * gyG));
            int b = round(sqrt(gxB * gxB + gyB * gyB));

            image[i][j].rgbtRed = r > 255 ? 255 : r;
            image[i][j].rgbtGreen = g > 255 ? 255 : g;
            image[i][j].rgbtBlue = b > 255 ? 255 : b;
        }
    }
}
