#include<iostream>
#include<opencv2/opencv.hpp>
#include<ctime>
#include<cstdlib>
using namespace std;
using namespace cv;

void getNoise(Mat image,double percent);
int main()
{
    Mat image=imread("../data/input_600_400.png");
    getNoise(image,0.15);
    imwrite("../data/intput_noise_600_400.png",image);
    return 0;
}

void  getNoise(Mat image,double percent)
{
    srand((unsigned)time(nullptr));
    int x,y;
    int dot=static_cast<int>(image.rows*image.cols*percent);
    for(int i=0;i<dot;i++)
    {
        x=rand()%image.rows;
        y=rand()%image.cols;
        image.ptr<Vec3b>(x)[y]=Vec3b(0,0,0);
    }
}