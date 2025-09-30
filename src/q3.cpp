#include <iostream>
#include <opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main()
{
    Mat image = imread("/Users/dawn/CS/Code/Project-opencv/data/input_600_400.png");
    Mat image_gray(image.rows, image.cols, CV_8UC1);
    for (int i = 0; i < image.rows; i++)
        for (int j = 0; j < image.cols; j++)
            image_gray.ptr<uchar>(i)[j] = image.ptr<Vec3b>(i)[j](0) * 0.0722 + image.ptr<Vec3b>(i)[j](1) * 0.7152 + image.ptr<Vec3b>(i)[j](2) * 0.2126;
    for (int i = 0; i < image.rows; i++)
        for (int j = 0; j < image.cols; j++)
            if (image_gray.ptr<uchar>(i)[j] < 128)
                image_gray.ptr<uchar>(i)[j] = 0;
            else
                image_gray.ptr<uchar>(i)[j] = 255;
    imwrite("/Users/dawn/CS/Code/Project-opencv/data/q3.png", image_gray);
    return 0;
}