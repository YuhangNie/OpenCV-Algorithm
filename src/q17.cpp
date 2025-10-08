#include <iostream>
#include <opencv2/opencv.hpp>
#include <cmath>
using namespace std;
using namespace cv;

int main()
{
    Mat image = imread("/Users/dawn/CS/Code/Project-opencv/data/input_600_400.png");
    cvtColor(image, image, COLOR_BGR2GRAY);
    Mat output;
    Mat kernel = (Mat_<int>(3, 3) << 
                  0, 1, 0,
                  1, -4, 1,
                  0, 1, 0);
    filter2D(image, output, -1, kernel);
    for (int i = 0; i < image.rows; i++)
        for (int j = 0; j < image.cols; j++)
        {
            Vec3b &point = output.ptr<Vec3b>(i)[j];
            point = Vec3b(abs(point[0]), abs(point[1]), abs(point[2]));
        }
    imwrite("../data/q17.8.png", output);
    return 0;
}