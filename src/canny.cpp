#include<iostream>
#include<opencv2/opencv.hpp>
#include<cmath>
using namespace std;
using namespace cv;

int main()
{
    Mat image=imread("../data/input_600_400.png",IMREAD_GRAYSCALE);

    //高斯平滑
    Mat imageSmooth,temp;
    Mat GaussianKernel=getGaussianKernel(5,1);
    filter2D(image,temp,-1,GaussianKernel);
    GaussianKernel=GaussianKernel.t();
    filter2D(temp,imageSmooth,-1,GaussianKernel);

    //Soble Kernel 5*5 x,y
    Mat SobelKernel_x(5,5,CV_32SC1),SobelKernel_y(5,5,CV_32SC1);
    SobelKernel_x=(Mat_<int>(5,5)<<-2,-4,0,4,2,-8,-16,0,16,8,-12,-24,0,24,12,-8,-16,0,16,8,-2,-4,0,4,2);
    SobelKernel_y=(Mat_<int>(5,5)<<-2,-8,-12,-8,-2,-4,-16,-24,-16,-4,0,0,0,0,0,4,16,24,16,4,2,8,12,8,2);

    //梯度和梯度角计算
    Mat dx,dy,d(image.rows,image.cols,CV_32FC1),theta(image.rows,image.cols,CV_32FC1);
    filter2D(imageSmooth,dx,CV_32FC1,SobelKernel_x);
    filter2D(imageSmooth,dy,CV_32FC1,SobelKernel_y);
        for(int i=0;i<image.rows;i++)
            for(int j=0;j<image.cols;j++)
            {
                //d=sqrt(dx^2+dy^2)
                d.ptr<float>(i)[j]=sqrt(dx.ptr<float>(i)[j]*dx.ptr<float>(i)[j]+
                dy.ptr<float>(i)[j]*dy.ptr<float>(i)[j]);
                //theta=dy/dx
                theta.ptr<float>(i)[j]=atan2(dy.ptr<float>(i)[j],dx.ptr<float>(i)[j]);
                
            }
    
    //分类梯度角
    // for(int i=0;i<theta.rows;i++)
    //     for(int j=0;j<theta.cols;j++)
    //     {
    //         float &t=theta.ptr<float>(i)[j];
    //         if(t>-M_PI/8 && t<=M_PI/8) t=0;
    //         else if((t>M_PI/8 && t<=M_PI*3/8) || (t>-M_PI*7/8 && t<=-M_PI*5/8)) t=M_PI/4;
    //         else if((t>M_PI*3/8 && t<=M_PI*5/8) || (t>-M_PI*5/8 && t<=-M_PI*3/8)) t=M_PI/2;
    //         else if((t>M_PI*5/8 && t<=M_PI*7/8) || (t>-M_PI*3/8 && t<=-M_PI/8)) t=M_PI*3/4;
    //     }
    Mat dTemp=d.clone();
    //非极值梯度抑制
    for(int i=0;i<image.rows;i++)
        for(int j=0;j<image.cols;j++)
        {
            float &t_d=dTemp.ptr<float>(i)[j],t_theta=theta.ptr<float>(i)[j];
            if(i-1<0 || i+1>=image.rows || j-1<0 || j+1>=image.cols) t_d=0;
            else
            {  
                //极值判断
                if(t_theta>-M_PI/8 && t_theta<=M_PI/8)
                {
                    if(!(t_d>=d.ptr<float>(i)[j-1] && t_d>=d.ptr<float>(i)[j+1])) t_d=0;
                }
                else if((t_theta>M_PI/8 && t_theta<=M_PI*3/8) || (t_theta>-M_PI*7/8 && t_theta<=-M_PI*5/8))
                {
                    if(!(t_d>=d.ptr<float>(i-1)[j+1] && t_d>=d.ptr<float>(i+1)[j-1])) t_d=0;
                }
                else if((t_theta>M_PI*3/8 && t_theta<=M_PI*5/8) || (t_theta>-M_PI*5/8 && t_theta<=-M_PI*3/8))
                {
                    if(!(t_d>=d.ptr<float>(i-1)[j] && t_d>=d.ptr<float>(i+1)[j])) t_d=0;
                }
                else if((t_theta>M_PI*5/8 && t_theta<=M_PI*7/8) || (t_theta>-M_PI*3/8 && t_theta<=-M_PI/8))
                {
                    if(!(t_d>=d.ptr<float>(i-1)[j-1] && t_d>=d.ptr<float>(i+1)[j+1])) t_d=0;
                }
            }
        }
    d=dTemp.clone();
    //双阈值二值化
    float Max=0;
    for(int i=0;i<image.rows;i++)
        for(int j=0;j<image.cols;j++)
            Max=max(d.ptr<float>(i)[j],Max);
    cout<<Max<<endl;
    float T_h=0.4*Max,T_l=0.5*T_h;
    //记录边缘类型
    Mat edgeType=Mat::zeros(image.rows,image.cols,CV_8UC1);
    for(int i=0;i<image.rows;i++)
        for(int j=0;j<image.cols;j++)
            if(d.ptr<float>(i)[j]>=T_h) edgeType.ptr<uchar>(i)[j]=2;
            else if(d.ptr<float>(i)[j]<T_h && d.ptr<float>(i)[j]>=T_l) edgeType.ptr<uchar>(i)[j]=1;
            else edgeType.ptr<uchar>(i)[j]=0;


    for(int i=0;i<image.rows;i++)
        for(int j=0;j<image.cols;j++)
        {
            // 二值化
            switch(edgeType.ptr<uchar>(i)[j])
            {
                case 0:
                    imageSmooth.ptr<uchar>(i)[j]=0;
                    break;
                case 1:
                {
                    //检查是否有强邻域
                    bool isH=0;
                    for(int m=i-1;m<=i+1;m++)
                        for(int n=j-1;n<=j+1;n++)
                            if(m>=0 && n>=0 && 2==edgeType.ptr<uchar>(m)[n]) isH=1;
                    if(isH) edgeType.ptr<uchar>(i)[j]=2,imageSmooth.ptr<uchar>(i)[j]=255;
                    break;
                }
                case 2:
                    imageSmooth.ptr<uchar>(i)[j]=255;
                    break;
            }
        }
    imwrite("../data/canny.png",imageSmooth);
    return 0;
}