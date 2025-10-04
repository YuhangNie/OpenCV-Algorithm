#include <iostream>
#include <cmath>
#include <opencv2/opencv.hpp>
#include <cstdlib>
using namespace std;
using namespace cv;

double **GetGaussianKernel(double sigma, int domain = 3);
void convolution(Mat image, double **GaussianKernel, int K);
int main()
{
    Mat image = imread("/Users/dawn/CS/Code/Project-opencv/data/input_600_400.png");
    if (image.empty())
    {
        cout << "Could not load image..." << endl;
    }
    double sigma = 3;
    double **arr = GetGaussianKernel(sigma);
    cout << "---Gaussian Kernel---" << endl;
    for (int i = 0; i < 2 * static_cast<int>(sigma * 3) + 1; i++)
    {
        for (int j = 0; j < 2 * static_cast<int>(sigma * 3) + 1; j++)
            printf("%5.4lf ", arr[i][j]);
        cout << endl;
    }
    cout << endl;
    convolution(image, arr, static_cast<int>(sigma * 3));
    imwrite("/Users/dawn/CS/Code/Project-opencv/data/q9.png", image);

    // 释放内存
    for (int i = 0; i < 2 * static_cast<int>(sigma * 3) + 1; i++)
        delete[] arr[i];
    delete[] arr;
    return 0;
}

double **GetGaussianKernel(double sigma, int domain)
{
    // 高斯核半径
    int K = static_cast<int>(sigma * domain);
    double **kernel = new double *[2 * K + 1];
    if (!kernel)
    {
        cout << "Allocate memory error! " << "Line: " << __LINE__ << endl;
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < 2 * K + 1; i++)
    {
        kernel[i] = new double[2 * K + 1];
        if (!kernel[i])
        {
            cout << "Allocate memory error! " << "Line: " << __LINE__ << endl;
            exit(EXIT_FAILURE);
        }
    }
    // 未归一化Gaussian Kernel
    for (int i = -K; i <= K; i++)
        for (int j = -K; j <= K; j++)
            kernel[i + K][j + K] = exp(-(i * i + j * j) / (2 * sigma * sigma));
    double sum = 0;
    for (int i = 0; i < 2 * K + 1; i++)
        for (int j = 0; j < 2 * K + 1; j++)
            sum += kernel[i][j];
    for (int i = 0; i < 2 * K + 1; i++)
        for (int j = 0; j < 2 * K + 1; j++)
            kernel[i][j] /= sum; // 归一化
    return kernel;
}

void convolution(Mat image, double **GaussianKernel, int K)
{
    // 临时存储卷积结果
    double **temp = new double *[image.rows];
    for (int i = 0; i < image.rows; i++)
    {
        temp[i] = new double[image.cols];
        if (!temp[i])
            cout << "Error: Could not allocate memory " << __LINE__ << endl;
    }
    for (int v = 0; v < 3; v++)
    {
        for (int i = 0; i < image.rows; i++)
        {
            for (int j = 0; j < image.cols; j++)
            {
                // convolution
                double sum = 0;
                for (int m = 0; m < 2 * K + 1; m++)
                    for (int n = 0; n < 2 * K + 1; n++)
                    {
                        // Zero填充
                        // sum += GaussianKernel[m][n] * ((i - K + m < 0 || j - K + n < 0 || i - K + m > image.rows - 1 || j - K + n > image.cols - 1) ? 0 : image.ptr<Vec3b>(i - K + m)[j - K + n][v]);

                        // 对称填充
                        // if (i - K + m < 0)
                        // {
                        //     if (j - K + n < 0)
                        //         sum += image.ptr<Vec3b>(-i + K - m)[-j + K - n][v] * GaussianKernel[m][n];
                        //     else if (j - K + n > image.cols - 1)
                        //         sum += image.ptr<Vec3b>(-i + K - m)[2 * (image.cols) - 1 - (j - K + n)][v] * GaussianKernel[m][n];
                        //     else
                        //         sum += image.ptr<Vec3b>(-i + K - m)[j - K + n][v] * GaussianKernel[m][n];
                        // }
                        // else if (i - K + m > image.rows - 1)
                        // {
                        //     if (j - K + n < 0)
                        //         sum += image.ptr<Vec3b>(2 * (image.rows - 1) - (i - K + m))[-j + K - n][v] * GaussianKernel[m][n];
                        //     else if (j - K + n > image.cols - 1)
                        //         sum += image.ptr<Vec3b>(2 * (image.rows - 1) - (i - K + m))[(2 * image.cols - 1) - (j - K + n)][v] * GaussianKernel[m][n];
                        //     else
                        //         sum += image.ptr<Vec3b>(2 * (image.rows - 1) - (i - K + m))[j - K + n][v] * GaussianKernel[m][n];
                        // }
                        // else
                        // {
                        //     if (j - K + n < 0)
                        //         sum += image.ptr<Vec3b>(i - K + m)[-j + K - n][v] * GaussianKernel[m][n];
                        //     else if (j - K + n > image.cols - 1)
                        //         sum += image.ptr<Vec3b>(i - K + m)[2 * (image.cols - 1) - (j - K + n)][v] * GaussianKernel[m][n];
                        //     else
                        //         sum += image.ptr<Vec3b>(i - K + m)[j - K + n][v] * GaussianKernel[m][n];
                        // }

                        //Circular填充
                        sum+=GaussianKernel[m][n]*image.ptr<Vec3b>(((i-K+m)%image.rows+image.rows)%image.rows)[((j-K+n)%image.cols+image.cols)%image.cols][v];
                    }
                temp[i][j] = sum;
            }
        }
        for (int i = 0; i < image.rows; i++)
            for (int j = 0; j < image.cols; j++)
                image.ptr<Vec3b>(i)[j][v] = static_cast<uchar>(temp[i][j]);
    }

    // 释放
    for (int i = 0; i < image.rows; i++)
        delete[] temp[i];
    delete[] temp;
}