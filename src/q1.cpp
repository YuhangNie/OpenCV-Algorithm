#include <opencv2/opencv.hpp>
#include <iostream>
using namespace std;
using namespace cv;

int main()
{
    Mat image = imread("/Users/dawn/CS/Code/Project-opencv/data/input_600_400.png");
    for (int i = 0; i < image.rows; i++)
        for (int j = 0; j < image.cols; j++)
        {
            Vec3b &point = image.ptr<Vec3b>(i)[j];
            int temp = point[0];
            point[0] = point[2];
            point[2] = temp;
        }
    imwrite("/Users/dawn/CS/Code/Project-opencv/data/q1.png", image);
    return 0;
}
