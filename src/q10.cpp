#include <iostream>
#include <opencv2/opencv.hpp>
#include <cstdlib>
using namespace std;
using namespace cv;

int compare(void const *x, void const *y)
{
    return *(int *)x - *(int *)y;
}

void medianFilter(Mat image, int K);
int main()
{
    Mat image = imread("/Users/dawn/CS/Code/Project-opencv/data/intput_noise_600_400.png");
    if (image.empty())
    {
        cout << "Could not load image..." << endl;
        return 1;
    }
    medianFilter(image, 1);
    imwrite("../data/q10.png", image);
    return 0;
}

void medianFilter(Mat image, int K)
{
    int size = 2 * K + 1;
    int *imageArr = new int[image.rows * image.cols];
    int *temp = new int[size * size]; // 排序数组
    for (int v = 0; v < 3; v++)
    {
        for (int i = 0; i < image.rows; i++)
            for (int j = 0; j < image.cols; j++)
            {
                for (int m = 0; m < size; m++)
                    for (int n = 0; n < size; n++)
                    {
                        temp[m * size + n] = image.ptr<Vec3b>(((i - K + m) % image.rows + image.rows) % image.rows)[((j - K + n) % image.cols + image.cols) % image.cols][v];
                    }
                qsort(temp, size * size, sizeof(int), compare);
                imageArr[image.cols * i + j] = temp[size * size / 2];
            }
        for (int i = 0; i < image.rows; i++)
            for (int j = 0; j < image.cols; j++)
                image.ptr<Vec3b>(i)[j][v] = imageArr[image.cols * i + j];
    }
}