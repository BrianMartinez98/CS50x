#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    float avg = 0;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            avg += image[i][j].rgbtRed;
            avg += image[i][j].rgbtGreen;
            avg += image[i][j].rgbtBlue;
            avg = round(avg / 3);
            image[i][j].rgbtRed = avg;
            image[i][j].rgbtGreen = avg;
            image[i][j].rgbtBlue = avg;
            avg = 0;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE temp;
    for (int row = 0; row < height; row++)
    {
        for (int j = width - 1; j >= width / 2; j--)
        {
            int i = width - 1 - j;
            temp = image[row][j];
            image[row][j] = image[row][i];
            image[row][i] = temp;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    float red = 0;
    float blue = 0;
    float green = 0;
    float counter = 0;
    RGBTRIPLE temp[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {

            for (int k = -1; k < 2; k++)
            {
                for (int m = -1; m < 2; m++)
                {
                    if (i + k < 0 || i + k > height - 1)
                    {
                        continue;
                    }

                    if (j + m < 0 || j + m > width - 1)
                    {
                        continue;
                    }
                    red += image[i + k][j + m].rgbtRed;
                    green += image[i + k][j + m].rgbtGreen;
                    blue += image[i + k][j + m].rgbtBlue;
                    counter++;
                }
            }
            temp[i][j].rgbtRed = round(red / counter);
            temp[i][j].rgbtBlue = round(blue / counter);
            temp[i][j].rgbtGreen = round(green / counter);
            red = 0;
            blue = 0;
            green = 0;
            counter = 0;
        }
    }
    for (int r = 0; r < height; r++)
    {
        for (int c = 0; c < width; c++)
        {
            image[r][c].rgbtRed = temp[r][c].rgbtRed;
            image[r][c].rgbtGreen = temp[r][c].rgbtGreen;
            image[r][c].rgbtBlue = temp[r][c].rgbtBlue;
        }
    }
    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    int redx = 0;
    int bluex = 0;
    int greenx = 0;
    int redy = 0;
    int bluey = 0;
    int greeny = 0;
    RGBTRIPLE temp1[height][width];
    int gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            redx = 0;
            bluex = 0;
            greenx = 0;
            redy = 0;
            bluey = 0;
            greeny = 0;

            for (int k = -1; k < 2; k++)
            {
                for (int m = -1; m < 2; m++)
                {
                    if (i + k < 0 || i + k > height - 1)
                    {
                        continue;
                    }

                    if (j + m < 0 || j + m > width - 1)
                    {
                        continue;
                    }
                    redx += image[i + k][j + m].rgbtRed * gx[k + 1][m + 1];
                    greenx += image[i + k][j + m].rgbtGreen * gx[k + 1][m + 1];
                    bluex += image[i + k][j + m].rgbtBlue * gx[k + 1][m + 1];
                    redy += image[i + k][j + m].rgbtRed * gy[k + 1][m + 1];
                    greeny += image[i + k][j + m].rgbtGreen * gy[k + 1][m + 1];
                    bluey += image[i + k][j + m].rgbtBlue * gy[k + 1][m + 1];
                }
            }

            int red = round(sqrt((redx * redx) + (redy * redy)));
            int blue = round(sqrt((bluex * bluex) + (bluey * bluey)));
            int green = round(sqrt((greenx * greenx) + (greeny * greeny)));

            temp1[i][j].rgbtRed = (red > 255) ? 255 : red;
            temp1[i][j].rgbtBlue = (blue > 255) ? 255 : blue;
            temp1[i][j].rgbtGreen = (green > 255) ? 255 : green;

        }
    }
    for (int r = 0; r < height; r++)
    {
        for (int c = 0; c < width; c++)
        {
            image[r][c].rgbtRed = temp1[r][c].rgbtRed;
            image[r][c].rgbtGreen = temp1[r][c].rgbtGreen;
            image[r][c].rgbtBlue = temp1[r][c].rgbtBlue;
        }
    }
    return;
}
