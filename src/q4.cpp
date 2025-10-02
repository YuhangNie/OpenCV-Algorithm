#include <iostream>
#include <opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main()
{
    Mat image = imread("/Users/dawn/CS/Code/Project-opencv/data/input_600_400.png");
    //转为灰度图
    Mat image_gray(image.rows, image.cols, CV_8UC1);
    for (int i = 0; i < image.rows; i++)
        for (int j = 0; j < image.cols; j++)
            image_gray.ptr<uchar>(i)[j] = image.ptr<Vec3b>(i)[j](0) * 0.0722 + image.ptr<Vec3b>(i)[j](1) * 0.7152 + image.ptr<Vec3b>(i)[j](2) * 0.2126;
    uchar grayArr[256]{};

    // 统计灰度值
    for (int i = 0; i < image_gray.rows; i++)
        for (int j = 0; j < image_gray.cols; j++)
            grayArr[image_gray.ptr<uchar>(i)[j]]++;
    for(int i=0;i<256;i++)
    {
        printf("%-3d:%-3d   ",i,(int)grayArr[i]);

        if(!((i+1)%5)) cout<<endl;
    }
    cout<<endl<<endl;

    double maxVar = 0;
    int bestThreshold=1;
    for (int t = 0; t <256; t++)
    {
        int small=0,big=0;
        //二分像素个数
        for(int i=0;i<t;i++) small+=grayArr[i];
        for(int i=t;i<256;i++) big+=grayArr[i];
        //平均
        double average_0=0,average_1=0;
        for(int i=0;i<t;i++)
            average_0+=grayArr[i] * i;
        average_0/=small;
        for(int i=t;i<256;i++)
            average_1+=grayArr[i] * i;
        average_1/=big;
        
        double target=(double)small/(image.rows*image.cols)*(double)big/(image.rows*image.cols)*(average_1-average_0)*(average_1-average_0);
        if(target>maxVar)
            maxVar=target,bestThreshold=t;
    }
    cout<<"Best Threshold="<<bestThreshold<<endl;
    cout<<"    Max Var   ="<<maxVar<<endl;

    //用最好的阈值 二值化图片
    for(int i=0;i<image_gray.rows;i++)
        for(int j=0;j<image_gray.cols;j++)
            if(image_gray.ptr<uchar>(i)[j]<bestThreshold) image_gray.ptr<uchar>(i)[j]=0;
            else image_gray.ptr<uchar>(i)[j]=255;
    imwrite("/Users/dawn/CS/Code/Project-opencv/data/q4.png",image_gray);
    return 0;
}