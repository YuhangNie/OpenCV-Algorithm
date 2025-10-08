#include<iostream>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main()
{
    Mat image=imread("../data/input_600_400.png"),resizeImage;
    resize(image,resizeImage,Size(1500,1000));
    imwrite("../data/input_1500_1000.png",resizeImage);
    return 0;
}