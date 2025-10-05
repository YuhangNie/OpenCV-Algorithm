#include<iostream>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main()
{
    Mat image=imread("/Users/dawn/CS/Code/Project-opencv/data/input_600_400.png");
    Mat output;
    Mat kernel=(Mat_<char>(3,3)<<0,1,0,1,-4,1,0,1,0);
    filter2D(image,output,-1,kernel);
    imwrite("../data/q17.png",output);
    return 0;
}