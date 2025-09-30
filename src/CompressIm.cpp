#include<iostream>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main()
{
    Mat image=imread("/Users/dawn/CS/Code/Project-opencv/data/input.png");
    Mat image_600_400;
    resize(image,image_600_400,Size(600,400));
    imwrite("/Users/dawn/CS/Code/Project-opencv/data/input_600_400.png",image_600_400);
    return 0;
}