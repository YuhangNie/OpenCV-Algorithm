#include <iostream>
#include <opencv2/opencv.hpp>
using namespace std;
using namespace cv;

const int hMax=1600;
const int lMax=0.4*hMax;
void hBackCallCanny(int pos,void *userPtr)
{
    *reinterpret_cast<int*>(userPtr)=pos*hMax/100.0;
    cout<<std::format("Update H={}",*reinterpret_cast<int*>(userPtr))<<endl;
}
void lBackCallCanny(int pos,void *userPtr)
{
    *reinterpret_cast<int*>(userPtr)=pos*lMax/100.0;
    cout<<std::format("Update L={}",*reinterpret_cast<int*>(userPtr))<<endl;
}

void initTrackbar(const string winName,int *hNow,int *lNow,const string hName="H %",const string lName="L %")
{
    int hpos=static_cast<float>(*hNow)/hMax*100;
    int lpos=static_cast<float>(*lNow)/lMax*100;
    createTrackbar(hName,winName,&hpos,100,hBackCallCanny,hNow);
    createTrackbar(lName,winName,&lpos,100,lBackCallCanny,lNow);
}

int main()
{
    Mat image = imread("../data/input_600_400.png", IMREAD_GRAYSCALE),output;
    int hNow=200,lNow=hNow*0.4;
    namedWindow("CANNY",WINDOW_AUTOSIZE);
    initTrackbar("CANNY",&hNow,&lNow);
    while(1)
    {
        Canny(image,output,hNow,lNow);
        imshow("CANNY",output);
        int key=waitKey(1);
        if(key==27) break;
    }
    return 0;
}

