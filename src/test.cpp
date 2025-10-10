#include<opencv2/opencv.hpp>
using namespace cv;
using namespace std;

int main()
{
    Mat image=imread("../data/input_600_400.png");
    imshow("Image",image);
    namedWindow("Image");
    waitKey(0);
    return 0;
}