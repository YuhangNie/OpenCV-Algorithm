#include<iostream>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main()
{
    Mat image=imread("../data/input_600_400.png");
    for(int i=0;i<image.rows/10;i++)
        for(int j=0;j<image.cols/10;j++)
        {
            int MaxR=0,MaxG=0,MaxB=0;
            for(int m=10*i;m<10*i+10;m++)
                for(int n=10*j;n<10*j+10;n++)
                {
                    MaxB=image.ptr<Vec3b>(m)[n][0]>MaxB?image.ptr<Vec3b>(m)[n][0]:MaxB;
                    MaxG=image.ptr<Vec3b>(m)[n][1]>MaxG?image.ptr<Vec3b>(m)[n][1]:MaxG;
                    MaxR=image.ptr<Vec3b>(m)[n][2]>MaxR?image.ptr<Vec3b>(m)[n][2]:MaxR;
                }
            for(int m=10*i;m<10*i+10;m++)
                for(int n=10*j;n<10*j+10;n++)
                    image.ptr<Vec3b>(m)[n]=Vec3b(MaxB,MaxG,MaxR);
        }
    imwrite("../data/q8.png",image);
    return 0;
}