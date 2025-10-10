#include <iostream>
#include <cmath>
#include <opencv2/opencv.hpp>
using namespace std;
using namespace cv;

Mat GetGaussianKernel(float sigma, int domain);
void Convolution(Mat image,Mat kernel);

int main()
{
    Mat kernel = GetGaussianKernel(2, 3);
    Mat image=imread("../data/input.png");
    if(image.empty())
    {
        cout<<"Could not load image..."<<endl;
        exit(EXIT_FAILURE);
    }
    Convolution(image,kernel);
    kernel=kernel.t();
    Convolution(image,kernel);
    imwrite("../data/test.png",image);
    return 0;
}

Mat GetGaussianKernel(float sigma, int domain)
{
    // domain截取高斯分布的范围,比如截取-3sigma到3sigma范围,domain取3
    int K = ceil(sigma * domain);
    Mat kernel(2 * K + 1, 1, CV_32FC1);
    float sum = 0;
    for (int i = -K; i <= K; i++)
        sum += kernel.ptr<float>(i + K)[0] = exp(-i * i / (2 * sigma * sigma));

    for (int i = 0; i < 2 * K + 1; i++)
        kernel.ptr<float>(i)[0] /= sum;
    return kernel;
}

void Convolution(Mat image, Mat kernel)
{
    int width = image.cols, higth = image.rows;
    Mat temp(higth, width, image.type());
    for (int d = 0; d < 3; d++)
    {
        for (int i = 0; i < higth; i++)
            for (int j = 0; j < width; j++)
            {
                float sum = 0;
                for (int m = 0; m < kernel.rows; m++)
                    for (int n = 0; n < kernel.cols; n++)
                        sum +=kernel.ptr<float>(m)[n]*image.ptr<Vec3b>(((m+i)%higth+higth)%higth)[((n+j)%width+width)%width][d];
                temp.ptr<Vec3b>(i)[j][d]=static_cast<uchar>(sum);
            }
        for(int i=0;i<higth;i++)
            for(int j=0;j<width;j++)
                image.ptr<Vec3b>(i)[j][d]=temp.ptr<Vec3b>(i)[j][d];
    }
}