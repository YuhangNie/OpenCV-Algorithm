#include <iostream>
#include <opencv2/opencv.hpp>
using namespace std;
using namespace cv;

int main()
{
    Mat image = imread("../data/input_600_400.png");
    // 10*10平均池化
    for (int i = 0; i < image.rows / 10; i++)
        for (int j = 0; j < image.cols / 10; j++)
        {
            int sumR = 0, sumG = 0, sumB = 0;
            for (int m = 10 * i; m < 10 * i + 10; m++)
                for (int n = 10 * j; n < 10 * j+10; n++)
                    sumB += image.ptr<Vec3b>(m)[n][0], sumG += image.ptr<Vec3b>(m)[n][1], sumR += image.ptr<Vec3b>(m)[n][2];
            for (int m = 10 * i; m < 10 * i + 10; m++)
                for (int n = 10 * j; n < 10 * j + 10; n++)
                {
                    image.ptr<Vec3b>(m)[n][0] = sumB / 100;
                    image.ptr<Vec3b>(m)[n][1] = sumG / 100;
                    image.ptr<Vec3b>(m)[n][2] = sumR / 100;
                    cout<<sumB/100<<' '<<sumG/100<<' '<<sumR/100<<endl;
                }
        }
    imwrite("../data/q7.png", image);
    return 0;
}