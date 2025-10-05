#include<iostream>
#include<opencv2/opencv.hpp>
using namespace std;
using namespace cv;

void meanFilter(Mat image,int K);
int main()
{
    Mat image=imread("/Users/dawn/CS/Code/Project-opencv/data/input_600_400.png");
    meanFilter(image,2);
    imwrite("../data/q11.png",image);
    return 0;
}

void meanFilter(Mat image,int K)
{
    int *imageArr=new int[image.rows*image.cols];
    for(int v=0;v<3;v++)
    {
        for(int i=0;i<image.rows;i++)
            for(int j=0;j<image.cols;j++)
            {
                int sum=0;
                for(int m=-K;m<=K;m++)
                    for(int n=-K;n<=K;n++)
                        sum+=image.ptr<Vec3b>(((i+m)%image.rows+image.rows)%image.rows)[((j+n)%image.cols+image.cols)%image.cols][v];
                imageArr[i*image.cols+j]=sum/((2*K+1)*(2*K+1));
            }
        for(int i=0;i<image.rows;i++)
            for(int j=0;j<image.cols;j++)
                image.ptr<Vec3b>(i)[j][v]=imageArr[image.cols*i+j];
    }
    delete[] imageArr;
}