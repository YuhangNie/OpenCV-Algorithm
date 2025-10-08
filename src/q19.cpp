#include <iostream>
#include <cmath>
#include <opencv2/opencv.hpp>
#include <cstdlib>
using namespace std;
using namespace cv;

double **GetGaussianKernel(double sigma, int domain = 3);

int main()
{
    double **GaussianKernel=GetGaussianKernel(1);
    Mat kernel(7,7,CV_32FC1);
    for(int i=0;i<7;i++)
        for(int j=0;j<7;j++)
            kernel.ptr<float>(i)[j]=GaussianKernel[i][j];
    Mat image=imread("../data/input_600_400.png");
    Mat GaussianConvolute;
    filter2D(image,GaussianConvolute,-1,kernel);
    imwrite("../data/q19.1.png",GaussianConvolute);
    Mat LoG;
    Mat Lkernel=(Mat_<int>(7,7)<<
            0,0,0, 1,0,0,0,
            0,0,0, 1,0,0,0,
            0,0,0, 1,0,0,1,
            1,1,1,-12,1,1,1,
            0,0,0, 1,0,0,0,
            0,0,0, 1,0,0,0,
            0,0,0, 1,0,0,0
        );
    filter2D(GaussianConvolute,LoG,-1,Lkernel);
    imwrite("../data/q19.2.png",LoG);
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