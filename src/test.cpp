#include <iostream>
#include<cmath>
#include <opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main()
{
    Mat image = imread("../data/input_600_400.png");
    for (int i = 0; i < image.rows; i++)
        for (int j = 0; j < image.cols; j++)
        {
            Vec3b point = image.ptr<Vec3b>(i)[j];
            image.ptr<Vec3b>(i)[j] = Vec3b(255-40*log10(1+point[0]),255-40*log10(1+point[1]),255-40*log10(1+point[2]));
        }
    imwrite("../data/test.png",image);
    return 0;
}