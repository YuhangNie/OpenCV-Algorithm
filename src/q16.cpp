#include<iostream>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main()
{
    Mat image=imread("../data/input_600_400.png");
    cvtColor(image,image,COLOR_BGR2GRAY);
    Mat output1,output2;
    Mat kernel_y=(Mat_<char>(3,3)<<-1,-1,-1,0,0,0,1,1,1);
    Mat kernel_x=(Mat_<char>(3,3)<<-1,0,1,-1,0,1,-1,0,1);
    filter2D(image,output1,-1,kernel_y);
    filter2D(image,output2,-1,kernel_x);
    imwrite("../data/q16_y.png",output1);
    imwrite("../data/q16_x.png",output2);
    return 0;
}