#include<iostream>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main()
{
    Mat image=imread("../data/input_600_400.png");

    Mat output;
    equalizeHist(image,output);
    imshow("Image",output);
    waitKey(0);
    return 0;
}