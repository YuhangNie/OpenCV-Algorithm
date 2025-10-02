#include<iostream>
#include<opencv2/opencv.hpp>
#include<cmath>
using namespace std;
using namespace cv;

Mat BGR2HSV(Mat image);
Mat HSV2BGR(Mat image);

int main()
{
    Mat image=imread("../data/input_600_400.png");
    Mat image_HSV=BGR2HSV(image);
    for(int i=0;i<image_HSV.rows;i++)
        for(int j=0;j<image_HSV.cols;j++)
            image_HSV.ptr<Vec3b>(i)[j][0]=(image_HSV.ptr<Vec3b>(i)[j][0]*2+180)%360/2;
    Mat image_BGR=HSV2BGR(image_HSV);
    imwrite("../data/q5.png",image_BGR);
    return 0;
}

Mat BGR2HSV(Mat image)
{
    Mat HSV(image.rows,image.cols,CV_8UC3);
    for(int i=0;i<image.rows;i++)
        for(int j=0;j<image.cols;j++)
        {
            uchar R=image.ptr<Vec3b>(i)[j][2];
            uchar G=image.ptr<Vec3b>(i)[j][1];
            uchar B=image.ptr<Vec3b>(i)[j][0];
            uchar Max=max(R,max(G,B)),Min=min(R,min(G,B));
            float V=Max,S=!Max?0:1-static_cast<float>(Min)/static_cast<float>(Max),H;
            if(Max==Min) H=0;
            else if(Max==R && G>=B) H=60*(static_cast<float>(G-B)/(Max-Min));
            else if(Max==R && G<B)  H=60*(static_cast<float>(G-B)/(Max-Min))+360;
            else if(Max==G) H=60*(static_cast<float>(B-R)/(Max-Min))+120;
            else H=60*(static_cast<float>(R-G)/(Max-Min))+240;
            HSV.ptr<Vec3b>(i)[j][0]=H/2;
            HSV.ptr<Vec3b>(i)[j][1]=S*255;
            HSV.ptr<Vec3b>(i)[j][2]=V;
        }
    return HSV;
}

Mat HSV2BGR(Mat image)
{
    Mat BGR(image.rows,image.cols,CV_8UC3);
    for(int i=0;i<image.rows;i++)
        for(int j=0;j<image.cols;j++)
        {
            int H= 2*image.ptr<Vec3b>(i)[j][0];
            float S=image.ptr<Vec3b>(i)[j][1]/255.0f,V=image.ptr<Vec3b>(i)[j][2]/255.0f;
            int h=H/60;
            float f=H/60.0f-h;
            float p=V*(1-S),q=V*(1-f*S),t=V*(1-(1-f)*S);
            Vec3b &point=BGR.ptr<Vec3b>(i)[j];
            switch(h)
            {
                case 0:
                    point=static_cast<Vec3b>(Vec3f(p*255,t*255,V*255));
                    break;
                case 1:
                    point=static_cast<Vec3b>(Vec3f(p*255,V*255,q*255));
                    break;
                case 2:
                    point=static_cast<Vec3b>(Vec3f(t*255,V*255,p*255));
                    break;
                case 3:
                    point=static_cast<Vec3b>(Vec3f(V*255,q*255,p*255));
                    break;
                case 4:
                    point=static_cast<Vec3b>(Vec3f(V*255,p*255,t*255));
                    break;
                case 5:
                    point=static_cast<Vec3b>(Vec3f(q*255,p*255,V*255));
                    break;
                default: break;
            }
        }
    return BGR;
}