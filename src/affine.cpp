#include<iostream>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main()
{
    Mat image=imread("../data/input_600_400.png");
    Mat output(image.rows,image.cols,image.type());
    for(int dim=0;dim<3;dim++)
        for(int i=0;i<image.rows;i++)
            for(int j=0;j<image.cols;j++)
                0.6*i-0.8*j>=0 && 0.6*i-0.8*j<image.rows && 0.8*i+0.6*j<image.cols?output.ptr<Vec3b>(static_cast<int>(0.6*i-0.8*j))[static_cast<int>(0.8*i+0.6*j)][dim]=image.ptr<Vec3b>(i)[j][dim]:0;
    imwrite("../data/affine.png",output);
    return 0;
}