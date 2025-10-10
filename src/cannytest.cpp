#include <iostream>
#include <opencv2/opencv.hpp>
using namespace std;
using namespace cv;

// 全局变量
Mat image;
int lowThreshold = 50;
int highThreshold = 150;
const int maxThreshold = 500;

// 滑动条回调函数
void onCannyThresholdChange(int, void *)
{
    // 确保低阈值不超过高阈值
    if (lowThreshold > highThreshold)
        lowThreshold = highThreshold;

    // 执行Canny边缘检测
    Mat edges;
    Canny(image, edges, lowThreshold, highThreshold);

    // 显示结果并更新窗口标题
    char title[100];
    snprintf(title,100, "Canny Edge Detection - Low: %d, High: %d", lowThreshold, highThreshold);
    imshow("Canny Edge Detection", edges);
    setWindowTitle("Canny Edge Detection", title);
}

int main()
{
    // 读取图像
    image = imread("../data/input_600_400.png", IMREAD_GRAYSCALE);
    if (image.empty())
    {
        cerr << "Error: Cannot load image!" << endl;
        return -1;
    }

    cout << "Adjust thresholds using trackbars. Press any key to exit." << endl;

    // 创建窗口和滑动条
    namedWindow("Canny Edge Detection", WINDOW_AUTOSIZE);
    createTrackbar("Low Threshold", "Canny Edge Detection",
                   &lowThreshold, maxThreshold, onCannyThresholdChange);
    createTrackbar("High Threshold", "Canny Edge Detection",
                   &highThreshold, maxThreshold, onCannyThresholdChange);

    // 初始显示
    onCannyThresholdChange(0, 0);

    // 等待按键退出
    waitKey(0);

    return 0;
}