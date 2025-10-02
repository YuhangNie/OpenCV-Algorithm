#include<iostream>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main()
{
    Mat image=imread("../data/input_600_400.png");
    for(int i=0;i<image.rows;i++)
        for(int j=0;j<image.cols;j++)
            for(int k=0;k<3;k++)
                if(image.ptr<Vec3b>(i)[j][k]>=0 && image.ptr<Vec3b>(i)[j][k]<64) image.ptr<Vec3b>(i)[j][k]=32;
                else if(image.ptr<Vec3b>(i)[j][k]>=64 && image.ptr<Vec3b>(i)[j][k]<128) image.ptr<Vec3b>(i)[j][k]=96;
                else if(image.ptr<Vec3b>(i)[j][k]>=128 && image.ptr<Vec3b>(i)[j][k]<192) image.ptr<Vec3b>(i)[j][k]=160;
                else image.ptr<Vec3b>(i)[j][k]=224;
                // image.ptr<Vec3b>(i)[j][k]=256/4*(image.ptr<Vec3b>(i)[j][k]*4/256)+256/8;
    imwrite("../data/q6.2.png",image);
    return 0;
}