#include <iostream>
#include<cmath>
#include <opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main()
{
    // 均衡化
    Mat image = imread("../data/input_600_400.png", IMREAD_GRAYSCALE);
    imwrite("../data/q23.2.png",image);
    float hist[256]{};
    for (int i = 0; i < image.rows; i++)
        for (int j = 0; j < image.cols; j++)
            hist[image.ptr<uchar>(i)[j]]++;
    for(int i=0;i<256;i++)
        cout<<std::format("{}: {}\n",i,hist[i]);
    cout<<endl;
    int sum = 0;
    float CDF[256]{};
    for (int i = 0; i < 256; i++)
    {
        sum+=hist[i];
        CDF[i]=sum;
    }
    for(int i=0;i<256;i++)
        CDF[i]/=image.cols*image.rows;
    for(int i=0;i<256;i++)
        cout<<std::format("{}: {}\n",i,255*CDF[i]);
    cout<<endl;
    for(int i=0;i<image.rows;i++)
        for(int j=0;j<image.cols;j++)
            image.ptr<uchar>(i)[j]=255*CDF[image.ptr<uchar>(i)[j]];
    imwrite("../data/q23.1.png",image);
    return 0;
}