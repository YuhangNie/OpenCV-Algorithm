#include<iostream>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main()
{
    Mat image=imread("/Users/dawn/CS/Code/Project-opencv/data/input_600_400.png");
    cvtColor(image,image,COLOR_BGR2GRAY);
    Mat output;
    Mat kernel=(Mat_<char>(3,3)<<-1,-2,-1,0,0,0,1,2,1);
    filter2D(image,output,-1,kernel);
    imwrite("../data/q15.2.png",output);
    return 0;
}