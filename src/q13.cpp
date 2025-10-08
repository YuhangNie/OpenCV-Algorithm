#include <iostream>
#include <opencv2/opencv.hpp>
#include <cstdlib>
using namespace std;
using namespace cv;

void maxMinFilter(Mat image, int K);

int compare(const void *x, const void *y)
{
    return *(int *)x - *(int *)y;
}
int main()
{
    Mat image = imread("../data/input_600_400.png");
    cvtColor(image,image,COLOR_BGR2GRAY);
    maxMinFilter(image, 1);
    imwrite("../data/q13.png", image);
    return 0;
}

void maxMinFilter(Mat image, int K)
{
    int size = 2 * K + 1;
    int *imageArr = new int[image.cols * image.cols];
    int *sort = new int[size * size];
    for (int v = 0; v < 3; v++)
    {
        for (int i = 0; i < image.rows; i++)
            for (int j = 0; j < image.cols; j++)
            {
                for (int m = -K; m <= K; m++)
                    for (int n = -K; n <= K; n++)
                        sort[(m + K) * size + n + K] = image.ptr<Vec3b>(((m + i) % image.rows + image.rows) % image.rows)[((n + j) % image.cols + image.cols) % image.cols][v];
                qsort(sort, size * size, sizeof(int), compare);
                imageArr[image.cols * i + j] = sort[size * size - 1] - sort[0];
            }
        for (int i = 0; i < image.rows; i++)
            for (int j = 0; j < image.cols; j++)
                image.ptr<Vec3b>(i)[j][v] = imageArr[i * image.cols + j];
    }
    delete[] sort;
    delete[] imageArr;
}