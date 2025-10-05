#include <iostream>
#include <opencv2/opencv.hpp>
using namespace std;
using namespace cv;

void motionFilter(Mat image, int K);
int main()
{
    Mat image = imread("../data/input_600_400.png");
    motionFilter(image, 3);
    imwrite("../data/q12.png", image);
    return 0;
}

void motionFilter(Mat image, int K)
{
    int size = 2 * K + 1;
    int *imageArr = new int[image.rows * image.cols];
    // Motion Kernel
    double *kernel = new double[size * size];
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            if (i == j)
                kernel[i * size + j] = 1.0 / size;
            else
                kernel[i * size + j] = 0;

    for (int v = 0; v < 3; v++)
    {
        for (int i = 0; i < image.rows; i++)
            for (int j = 0; j < image.cols; j++)
            {
                double sum = 0;
                for (int m = -K; m <= K; m++)
                    for (int n = -K; n <= K; n++)
                        sum += kernel[(m + K) * size + n + K] * image.ptr<Vec3b>(((m + i) % image.rows + image.rows) % image.rows)[((n + j) % image.cols + image.cols) % image.cols][v];
                imageArr[i * image.cols + j] = static_cast<int>(sum);
            }
        for (int i = 0; i < image.rows; i++)
            for (int j = 0; j < image.cols; j++)
                image.ptr<Vec3b>(i)[j][v] = imageArr[i * image.cols + j];
    }
    delete[] imageArr;
    delete[] kernel;
}