#include<iostream>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main()
{
    Mat image=imread("../data/input_600_400.png");
    if(image.empty())
    {
        cout<<"Could not load image..."<<endl;
        exit(EXIT_FAILURE);
    }
    Mat output(200,300,image.type());
    for(int dim=0;dim<3;dim++)
        for(int i=0;i<200;i++)
            for(int j=0;j<300;j++)
                output.ptr<Vec3b>(i)[j][dim]=image.ptr<Vec3b>(i*2)[j*2][dim];
    imwrite("../data/q25.png",output);
    return 0;
}