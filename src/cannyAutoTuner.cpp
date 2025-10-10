#include <iostream>
#include <opencv2/opencv.hpp>
using namespace std;
using namespace cv;

const int hMax = 1600;
const int lMax = 0.4 * hMax;
int hNow = 200, lNow = 80;
bool autoMode = false;

// 评估边缘质量
double evaluateEdgeQuality(const Mat &edges)
{
    int edgePixels = countNonZero(edges);
    int totalPixels = edges.rows * edges.cols;
    double edgeRatio = (double)edgePixels / totalPixels;

    // 理想边缘比例 5%-15%
    double ratioScore = 1.0 - abs(edgeRatio - 0.10) / 0.10;
    ratioScore = max(0.0, min(1.0, ratioScore));

    // 连通性评分
    Mat labels;
    int numComponents = connectedComponents(edges, labels);
    double connectivityScore = 1.0 / (1.0 + numComponents / 50.0);

    return 0.5 * ratioScore + 0.5 * connectivityScore;
}

// 自动优化参数
pair<int, int> autoOptimize(const Mat &image)
{
    double bestScore = 0;
    int bestH = 100, bestL = 50;

    cout << "开始自动优化参数..." << endl;

    // 粗搜索
    for (int h = 50; h <= 400; h += 20)
    {
        int l = h * 0.4;
        Mat edges;
        Canny(image, edges, l, h);
        double score = evaluateEdgeQuality(edges);

        if (score > bestScore)
        {
            bestScore = score;
            bestH = h;
            bestL = l;
        }
    }

    // 精细搜索
    int searchRange = 30;
    bestScore = 0;
    for (int h = max(50, bestH - searchRange);
         h <= min(400, bestH + searchRange); h += 5)
    {
        int l = h * 0.4;
        Mat edges;
        Canny(image, edges, l, h);
        double score = evaluateEdgeQuality(edges);

        if (score > bestScore)
        {
            bestScore = score;
            bestH = h;
            bestL = l;
        }
    }

    cout << "优化完成! 最佳参数: H=" << bestH << ", L=" << bestL
         << ", 评分=" << bestScore << endl;

    return {bestH, bestL};
}

void hBackCallCanny(int pos, void *userPtr)
{
    *reinterpret_cast<int *>(userPtr) = pos * hMax / 100.0;
    lNow = hNow * 0.4; // 保持比例
    cout << "H=" << *reinterpret_cast<int *>(userPtr)
         << ", L=" << lNow << endl;
}

void lBackCallCanny(int pos, void *userPtr)
{
    *reinterpret_cast<int *>(userPtr) = pos * lMax / 100.0;
    cout << "L=" << *reinterpret_cast<int *>(userPtr) << endl;
}

void initTrackbar(const string winName, int *hNow, int *lNow)
{
    int hpos = static_cast<float>(*hNow) / hMax * 100;
    int lpos = static_cast<float>(*lNow) / lMax * 100;
    createTrackbar("H %", winName, &hpos, 100, hBackCallCanny, hNow);
    createTrackbar("L %", winName, &lpos, 100, lBackCallCanny, lNow);
}

int main()
{
    Mat image = imread("../data/test_canny.png", IMREAD_GRAYSCALE);
    if (image.empty())
    {
        cout << "无法加载图像!" << endl;
        return -1;
    }

    Mat output;
    namedWindow("Canny 边缘检测 (按 'A' 自动优化, ESC 退出)", WINDOW_AUTOSIZE);
    initTrackbar("Canny 边缘检测 (按 'A' 自动优化, ESC 退出)", &hNow, &lNow);

    cout << "按键说明:" << endl;
    cout << "  A/a - 自动优化参数" << endl;
    cout << "  ESC - 退出程序" << endl;
    cout << "  拖动滑块 - 手动调整参数" << endl
         << endl;

    while (true)
    {
        Canny(image, output, lNow, hNow);

        // 显示当前参数
        Mat display = output.clone();
        cvtColor(display, display, COLOR_GRAY2BGR);
        string info = "H=" + to_string(hNow) + ", L=" + to_string(lNow);
        putText(display, info, Point(10, 30),
                FONT_HERSHEY_SIMPLEX, 1, Scalar(0, 255, 0), 2);

        imshow("Canny 边缘检测 (按 'A' 自动优化, ESC 退出)", display);

        int key = waitKey(30);
        if (key == 27)
        { // ESC
            break;
        }
        else if (key == 'a' || key == 'A')
        {
            auto [optH, optL] = autoOptimize(image);
            hNow = optH;
            lNow = optL;

            // 更新滑块位置
            setTrackbarPos("H %", "Canny 边缘检测 (按 'A' 自动优化, ESC 退出)",
                           hNow * 100 / hMax);
            setTrackbarPos("L %", "Canny 边缘检测 (按 'A' 自动优化, ESC 退出)",
                           lNow * 100 / lMax);
        }
    }

    return 0;
}
