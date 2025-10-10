[TOC]

# OpenCV Algorithm

## 通道交换(Exchange Channels)

BGR->RGB

```markdown
function channel_swap(image):
    for each pixel (y, x) in image:
        temp = image[y, x].B
        image[y, x].B = image[y, x].R
        image[y, x].R = temp
    return image
```

|                            Input                             |                            Ouput                             |
| :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![input_600_400](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20250930120618931.png) | ![q1](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20250930120627249.png) |





## 灰度化(Grayscale)

灰度是一种图像亮度的表示方法，通过加权平均计算(权重之和为1):
$$
Y = 0.2126\  R + 0.7152\  G + 0.0722\  B
$$

```markdown
function RGB_to_Gray(image):
    height = image.rows
    width  = image.cols
    gray_image = new Matrix(height, width)

    for y from 0 to height-1:
        for x from 0 to width-1:
            R = image[y, x].R
            G = image[y, x].G
            B = image[y, x].B

            # 加权平均法 (Rec.709)
            gray_value = 0.2126 * R + 0.7152 * G + 0.0722 * B

            gray_image[y, x] = round(gray_value)

    return gray_image
```

|                            Input                             |                            Output                            |
| :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![input_600_400](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20250930120734490.png) | ![q2](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20250930120757903.png) |



## 阈值二值化(Thresholding Binarization)

### 全局阈值算法(Global Thresholding)

==在转换为单通道灰度图像==基础上对亮度分类,灰度的阈值设置为$128$来进行二值化

设输入像素点坐标是$(x,y)$,输入图像是$f(x,y)$,将输入的灰度值归一化,输出全局阈值时$T$,输出二值化图片是$g(x,y)$
$$
\boxed{g(x,y)=
\begin{cases}
0& (\text{if}\ f(x,y)<T)\\
1& (\text{if}\ f(x,y)>=T)
\end{cases}}
$$
以上是标准算法,如果不归一化,取$T=128$,则有:
$$
\boxed{y=
\begin{cases}
0& (\text{if}\ y < 128) \\
255& (\text{else})
\end{cases}}
$$


|                            Input                             |                            Output                            |
| :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20250930120741222.png) | ![q3](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20250930120811639.png) |

### [大津二值化算法(Otsu's Method)](https://en.wikipedia.org/wiki/Otsu's_method)

==同样在灰度化基础上==对每个像素点二值化,只不过需要先找到一个阈值来二分,使得这样二分效果是最好的.

数学原理如下:

- $t$: 当前阈值
- $p_i$: 灰度值为$i$的频率
- $\omega_0(t)$:小于阈值$t$的像素比例(背景)
- $\omega_1(t)$:大于等于阈值$t$像素比例(前景)
- $\mu_0(t)$:背景像素点平均值
- $\mu_1(t)$:前景像素点平均值
- $\sigma^2_B(t)$:类间方差

有
$$
\boxed{\max_{t=1,2,\cdots,255}\{\sigma^2_B(t)=\omega_0(t)\omega_1(t)[\mu_1(t)-\mu_0(t)]^2\}}\\
\boxed{其中\mu_k=\frac{1}{\omega_k}\Sigma_{i=1}^{t-1} i\cdot p_i,k=0,1}
$$

> 意义: 表示前景和背景的差距,差距越大表示二分类效果越好,前面乘上所占的权重为了防止极端情况,将大部分像素点归到同一类.
>
> 只需枚举所有的$t$即可找到最好的阈值

```
1. 统计0-255灰度值频数
2. 阈值t 0-255开始遍历直至找到最大类间方差
3. 计算前景和背景像素点总数(用t划分前景和背景),计算前景和背景灰度平均值
```

|                            Input                             |                            Output                            |
| :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![input_600_400](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20250930165345781.png) | ![](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20250930165336283.png) |



## [色彩空间转换(Color Space Convert)](https://en.wikipedia.org/wiki/HSL_and_HSV)

- RGB: 用R,G,B三种颜色以及比例确定一个像素点的颜色,每个通道可以是8位uchar,16位ushort,32位float

- HSV: 用H:色相,S:饱和度, V:明度确定一个像素点的颜色,H取值为$0-360^\circ$,S,V取值为0-100,图像相当于一个圆柱(圆锥,V=0时候无论取什么值都是黑色,收敛到一个点,V增大的时候的可以组成颜色的范围也扩大)

	![img](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251001192426160.png)

### RGB2HSV

设 $ ( R, G, B \in [0, 255] ) $ 为红、绿、蓝通道的整数值,先对$(R,G,B)$归一化,即$(\frac{R}{255},\frac{G}{255},\frac{B}{255})$

定义:   ($(R,G,B)$已归一化)

$$ \text{max} = \max(R, G, B) $$

$$ \text{min} = \min(R, G, B) $$

$$ \Delta = \text{max} - \text{min} $$

------

####  色相（Hue）

$$ \boxed{H = \begin{cases}
0^\circ, & \text{if } \text{max} = \text{min} \\
60^\circ \times \frac{G - B}{\Delta} + 0^\circ, & \text{if } \text{max} = R \text{ and } G \geq B\\
60^\circ \times \frac{G - B}{\Delta} + 360^\circ, & \text{if } \text{max} = R \text{ and } G < B\\
60^\circ \times \frac{B - R}{\Delta} + 120^\circ, & \text{if } \text{max} = G\\
60^\circ \times \frac{R - G}{\Delta} + 240^\circ, & \text{if } \text{max} = B
\end{cases} }$$

####  饱和度（Saturation）

$$ \boxed{S = \begin{cases} 0, & \text{max} = 0 \\ \frac{\Delta}{\text{max}}, & \text{otherwise} \end{cases} }$$

####  明度（Value）

$ \boxed{V = \max}$

####  HSV 分量取值

|  分量  |  符号   |        取值范围         |    单位    |
| :----: | :-----: | :---------------------: | :--------: |
|  色相  | $( H )$ | $ [0^\circ, 360^\circ)$ | 角度（度） |
| 饱和度 | $( S )$ |        $[0, 1]$         |   无单位   |
|  明度  | $( V )$ |        $[0, 1]$         |   无单位   |

> [!warning]
>
> 这里计算得到$HSV$值替换图像的像素点的时候注意要转换一下,$OpenCV$使用的值和理论值不一样,存在线形转换主要为了节省一位.
>
> | 通道 | 含义                | OpenCV 范围             | 理论范围                |
> | ---- | ------------------- | ----------------------- | ----------------------- |
> | H    | 色相 (Hue)          | $ [0^\circ, 180^\circ)$ | $ [0^\circ, 360^\circ)$ |
> | S    | 饱和度 (Saturation) | $ [0^\circ, 255^\circ]$ | $[0, 1]$                |
> | V    | 明度 (Value)        | $ [0^\circ, 255^\circ]$ | $[0, 1]$                |

|                            Input                             |                            Output                            |
| :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![input_600_400](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251001202031448.png) | ![q5.1](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251001202046725.png) |

```cpp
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
            //逐个像素点转换,对整个向量隐式转换舍入规则不是截断也不是舍入
            HSV.ptr<Vec3b>(i)[j][0]=H/2;
            HSV.ptr<Vec3b>(i)[j][1]=S*255;
            HSV.ptr<Vec3b>(i)[j][2]=V;
        }
    return HSV;
}
```



### HSV2RGB

给定在$HSV$中$(h, s, v)$值定义的一个颜色,$h\in [0,360^\circ)$, $s,v\in[0,1]$,计算得到$(r,g,b)$取值也是$[0,1]$.
$$
h_{i}=\left\lfloor\frac{h}{60}\right\rfloor\\
f=\frac{h}{60}-h_{i}\\
p=v \times(1-s)
q=v \times(1-f \times s)\\
t=v \times(1-(1-f) \times s)
$$

对于每个颜色向量$(r, g, b)$,
$$
\boxed{(r, g, b)=\left\{\begin{array}{ll}
(v, t, p), & \text { if } h_{i}=0 \\
(q, v, p), & \text { if } h_{i}=1 \\
(p, v, t), & \text { if } h_{i}=2 \\
(p, q, v), & \text { if } h_{i}=3 \\
(t, p, v), & \text { if } h_{i}=4 \\
(v, p, q), & \text { if } h_{i}=5
\end{array}\right.}
$$



|                            Input                             |                            Output                            |
| :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![q5.2](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251001222128749.png) | ![HSV2BGR](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251001222141727.png) |

```cpp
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
```

## 色彩量化(Color Quantization)

色彩量化是指：**在尽量保持图像视觉效果的前提下，将图像中使用的颜色数量减少**。

- 原始图像：通常是 $24$ 位真彩色（$RGB$ 各 $8$ 位，共 $16,777,216$种颜色）。
- 量化后：可能只保留 $256$ 色、$16$ 色，甚至更少。

这样做的目的包括：

- **压缩存储**（如 GIF、PNG 索引色）
- **适配硬件限制**（早期显卡/嵌入式设备只能显示有限颜色）
- **风格化效果**（艺术化、复古化）
- **加速处理**（减少颜色类别，便于分割/聚类）

### 均匀量化(Uniform Quantization)

**符号说明**

|          符号           |                             含义                             |
| :---------------------: | :----------------------------------------------------------: |
|           $x$           |                         输入的连续值                         |
|         $\beta$         |                         量化区间下界                         |
|        $\alpha$         |                         量化区间上界                         |
|       $q_{\min}$        |                  离散最小量化级别(组号最小)                  |
|       $q_{\max}$        |                  离散最大量化级别(组号最大)                  |
|           $N$           |         量化级数(分组数)，等于 $q_{\max}-q_{\min}+1$         |
|        $\Delta$         | 量化步长，等于 $\dfrac{\alpha - \beta}{q_{\max} - q_{\min}}$ |
|         $Q(x)$          |              量化函数得到量化索引,还需要反量化               |
| $\mathrm{round}(\cdot)$ |                         四舍五入函数                         |
|        $\hat x$         |                       反量化后的近似值                       |

#### 1. 区间划分

将连续变量 $x$ 的取值区间 $[\beta,\alpha]$ 划分为 $N = q_{\max} - q_{\min} + 1$ 个等宽子区间，每个子区间长度为 $\Delta = \dfrac{\alpha - \beta}{q_{\max} - q_{\min}}$。

#### 2. 基本量化与反量化映射

- 量化($\text{Quantization}$) :   $Q(x) = q_{\min}+ \mathrm{round}(\frac{x - \beta}{\Delta})$

- 反量化($\text{Dequantization}$):  $\hat x=\beta+(Q(x)-q_{min}+\delta)\cdot\Delta$,其中$\delta \in [0,1)$
	
	常用取值:
	
	- $\hat x = \beta + (Q(x) - q_{\min})\cdot\Delta$,(映射到区间左端点,更常用)
	- $\hat x = \beta + (Q(x) - q_{\min}+\frac{1}{2})\cdot\Delta$(区间中点)
	



> [!warning]
>
> $Q(x)$返回的是一个量化索引,即返回的是分组的索引,还需要一个映射函数(反量化)将每个$x$映射到对应值,通常映射到每个区间的中点或者端点

以下是将$(R,G,B)$色彩量化后的结果,对图像失真不是很多,量化级数$N=4$.,每一个通道数都通过上面的计算换算
$$
\boxed{\hat x=(Q(x)+\frac{1}{2})\cdot\Delta,\text{其中}Q(x)=[\frac{x\cdot N}{256}]}
$$


|                            Input                             |                            Output                            |
| :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![input_600_400](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251002141142041.png) | ![q6](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251002141147835.png) |



### K-Means算法

待补充…



## 池化(Pooling)

**核心思想**

将图像划分为不重叠(或重叠)的小区域(池化窗口),对每个区域内的像素值进行聚合,用一个代表值替代整个区域

**符号说明**

|        符号         |           含义            |
| :-----------------: | :-----------------------: |
|         $I$         |      输入图像(Input)      |
|         $O$         |     输出图像(Output)      |
|       $H, W$        |   输入图像的高度和宽度    |
|      $H', W'$       |   输出图像的高度和宽度    |
|      $I(i,j)$       |   位置 $(i,j)$ 的像素值   |
|      $O(p,q)$       | 输出位置 $(p,q)$ 的像素值 |
|         $K$         |       池化窗口大小        |
|         $S$         |    步长(窗口移动距离)     |
| $\mathcal{W}_{p,q}$ |  位置 $(p,q)$ 的池化窗口  |

### 平均池化(Average Pooling)

**数学原理**

$$\boxed{O(p,q) = \frac{1}{K^2} \sum_{(i,j) \in \mathcal{W}_{p,q}} I(i,j)}$$

**展开形式**:

$$\boxed{O(p,q) = \frac{1}{K^2} \sum_{m=0}^{K-1} \sum_{n=0}^{K-1} I(pS+m, qS+n)}$$

**符号说明**:

- $K^2$: 窗口内像素总数(归一化因子)
- $I(pS+m, qS+n)$: 输入图片$I$在 $(pS+m,qS+n)$ 的像素值

### 最大池化(Maximum Pooling)

**数学原理**

$$\boxed{O(p,q) = \max_{(i,j) \in \mathcal{W}_{p,q}} I(i,j)}$$

**展开形式**:

$$\boxed{O(p,q) = \max {I(pS+m, qS+n) : 0 \leq m < K, 0 \leq n < K}}$$

**符号说明**:

- $\max$: 取窗口内所有像素的最大值
- $I(pS+m, qS+n)$: 输入图片$I$在 $(pS+m,qS+n)$ 的像素值



平均池化演示:

|                            Input                             |                            Output                            |
| :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![input_600_400](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251003155115101.png) | ![q7](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251003155126223.png) |

## 卷积(Convolution)

> [!note] 
>
> 关于"卷积"术语的说明
>
> **严格的数学卷积**定义为:
> $$
> (I * K)[m,n] = \sum_{i=-\infty}^{+\infty}\sum_{j=-\infty}^{+\infty} I[i,j] \cdot K[m-i, n-j]
> $$
> 需要对卷积核翻转180°(索引$K[m-i,n-j]$相当于翻转操作)。
>
> **图像处理中的"卷积"**实际上是**互相关**(cross-correlation)运算:
> $$
> (I \star K)[m,n] = \sum_{i=+\infty}^{+\infty}\sum_{j=+\infty}^{+\infty} I[i,j] \cdot K[m+i, n+j]
> $$
> 卷积核保持原样,直接进行加权求和,无需翻转。
>
> **本文遵循图像处理惯例,使用"卷积"一词指代互相关运算**,原因如下:
>
> 1. **主流卷积核对称**: 高斯核、均值核、拉普拉斯核都是中心对称的,翻转后不变
> 2. **非对称核的设计**: Sobel等非对称核在设计时已考虑不翻转的使用方式
> 3. **工程实现标准**: OpenCV的`filter2D`等函数实现的就是互相关
> 4. **深度学习惯例**: PyTorch、TensorFlow的"卷积层"也是互相关实现
>
> 如需严格数学卷积,需手动将卷积核翻转180°后再使用。



数学公式:
$$
\boxed{O(m,n)=\sum_{i=-K}^K\sum_{j=-K}^K\hat I(m+i,n+j)\cdot\text{Kernel}[i,j],\quad 0\leq m<H,0\leq n<W}
$$
说明:

- 卷积核$\text{Kernel}$通常是$(2K+1)*(2K+1)$矩阵与图像卷积
- $\hat I(m,n)$是由$I(m,n)$边界处理后得到的
- 可以设置步长跳过一些像素点:

加上步长参数:
$$
\boxed{O(m, n) = \sum_{i=-K}^{K}\sum_{j=-K}^{K} \hat{I}(m \cdot s_y + i, n \cdot s_x + j) \cdot\text{Kernel}[i,j],\quad 0 \leq m < H_{out}, \quad 0 \leq n < W_{out}}
$$
其中:
$$
\boxed{H_{out} = \left\lfloor \frac{H + 2p_y - (2K+1)}{s_y} \right\rfloor + 1,\quad W_{out} = \left\lfloor \frac{W + 2p_x - (2K+1)}{s_x} \right\rfloor + 1}
$$

> $H_{out},W_{out}$末尾都加1表示每行和列最后一个像素点都需要卷积运算,即使可能在步长中跳过

- $H, W$ 是原始输入图像尺寸
- $p_x, p_y$ 是填充大小
- $K$是卷积半径
- $s_x, s_y$ 是步长

### 可分离核

> - 如果卷积核可以分解为两个列向量[外积](https://en.wikipedia.org/wiki/Outer_product),则这个核是可分离的.比如$\begin{bmatrix}1&1&1\\1&1&1 \end{bmatrix}=\begin{bmatrix}1\\1 \end{bmatrix}\begin{bmatrix}1&1&1 \end{bmatrix}$
>
> - 可分离核$\rank <=1$

如果卷积核可分离:$K=\alpha \beta^T,\quad \text{其中}\alpha=\begin{bmatrix}a_1\\a2\\ \vdots \\a_{2r+1} \end{bmatrix},\quad \beta=\begin{bmatrix}b_1\\b2\\ \vdots \\b_{2s+1} \end{bmatrix}$

则有:
$$
\boxed{I\star K=I\star (\alpha \beta^T)=I\star \alpha \star \beta}
$$
$\text{Proof}:$(有限多重求和可任意交换次序)
$$
\begin{align*}
O(m,n) &= \sum_{i=-r}^{r} \sum_{j=-s}^{s} \hat{I}(m+i, n+j) \cdot K(i,j) \\
&= \sum_{i=-r}^{r} \sum_{j=-s}^{s} \hat{I}(m+i, n+j) \cdot (\alpha(i) \cdot \beta(j)) \\
&= \sum_{j=-s}^{s} \beta(j) \left( \sum_{i=-r}^{r} \hat{I}(m+i, n+j) \cdot \alpha(i) \right) \\
&= (\hat{I} \star \alpha) \star \beta
\end{align*}
$$
将可分离核分离卷积可以显著降低计算量

> 对于宽高为$W,H$图像,使用$R*S$的卷积核卷积运算,复杂度是$O(WHRS)$,将可分离核分离卷积,复杂度为$O(WH(R+S))$,效率大大提高

对于高斯核卷积来说,$G(x,y)=\frac{1}{\sqrt{2\pi}\sigma}\exp(-\frac{x^2}{2\sigma^2})\cdot \frac{1}{\sqrt{2\pi}\sigma}\exp(-\frac{y^2}{2\sigma^2})=G(x)G(y)$,即高斯核是可分离的,有$K=G\cdot G^T,\quad \text{其中}G=\begin{bmatrix} g[0]\\g[1]\\ \vdots\\ g[r] \end{bmatrix},\quad g[r]=k\exp(-\frac{r^2}{2\sigma^2})$[^1],通过分离核降低计算复杂度





### OpenCV filter2D

> OpenCV提供filter2D函数进行卷积操作

```cpp
void cv::filter2D(
    InputArray src,           // 输入图像
    OutputArray dst,          // 输出图像
    int ddepth,              // 输出图像深度
    InputArray kernel,        // 卷积核
    Point anchor = Point(-1,-1),  // 锚点位置
    double delta = 0,        // 添加到结果的可选值
    int borderType = BORDER_DEFAULT  // 边界处理方式
);
```

参数说明:

- `src`: 输入的图像

- `dst`: 输出图像

- `ddepth`: 输出深度

	|    值    |       含义        |  使用场景  |
	| :------: | :---------------: | :--------: |
	|   `-1`   |    与输入相同     |   最常用   |
	| `CV_8U`  | 8位无符号 (0-255) |  标准图像  |
	| `CV_16S` |    16位有符号     |  避免溢出  |
	| `CV_32F` |     32位浮点      | 高精度计算 |
	| `CV_64F` |     64位浮点      |  科学计算  |

- `kernel`: 卷积核

	```cpp
	// 必须是单通道浮点或双精度矩阵
	cv::Mat kernel = (cv::Mat_<float>(3,3) << 
	    -1, 0, 1,
	    -2, 0, 2,
	    -1, 0, 1);  // Sobel-x
	
	// 或者
	cv::Mat kernel = cv::Mat::ones(5, 5, CV_32F) / 25.0f;  // 均值滤波
	```

- `anchor`: 锚点,默认卷积核中心

- `delta`: $\text{dst}=\text{src}+\delta$,默认$\delta=0$

- `borderType`: 边界处理,填充边界的方式,默认镜像填充

	|         常量         |  值  |       说明       |
	| :------------------: | :--: | :--------------: |
	|   `BORDER_DEFAULT`   |  4   |   默认（反射）   |
	|  `BORDER_CONSTANT`   |  0   |     常数填充     |
	|  `BORDER_REPLICATE`  |  1   |     边缘复制     |
	|   `BORDER_REFLECT`   |  2   |       反射       |
	|    `BORDER_WRAP`     |  3   |     周期环绕     |
	| `BORDER_REFLECT_101` |  4   | 反射(不重复边界) |
	|  `BORDER_ISOLATED`   |  16  |   ROI独立处理    |

## 滤波(Filter)

### 低通滤波(平滑核)

#### [高斯滤波(Gaussian Filter)](https://en.wikipedia.org/wiki/Gaussian_filter)

> 高斯滤波是均值滤波的扩展,均值滤波是将每个像素点为中心的$(2K+1)*(2K+1)$窗口取均值,缺点是容易受到边缘数据的污染,高斯滤波通过计算高斯卷积核与上述窗口卷积运算,使得滤波后的值大部分权重在于中心点,减少边缘像素的影响,图像模糊效果更平滑,对于高斯噪声去噪有显著作用,但是不能去除椒盐噪声.
>
> **时间复杂度**: $O(HW \cdot K^2)$ (每个像素点与$(2K+1)^2$大小的卷积核卷积)

一维高斯密度函数$X\sim\mathcal{N}(\mu,\sigma^2)$
$$
f(x;\mu,\sigma)=\frac{1}{\sqrt{2\pi}\sigma}\exp(-\frac{(x-\mu)^2}{2\sigma^2})
$$
二维高斯密度函数$X\sim \mathcal{N}(\mu,\Sigma)$,其中$X\text{为二维随机变量},X=\begin{bmatrix}X_1\\X_2 \end{bmatrix},\mu\text{为均值向量},\mu=\begin{bmatrix}\mu_1 \\ \mu_2 \end{bmatrix},\Sigma\text{为协方差矩阵,必须是对称正定矩阵}$
$$
f(x;\mu,\Sigma)=\frac{1}{2\pi\sqrt{\det{\Sigma}}}\exp(-\frac{1}{2}\cdot(x-\mu)^T\Sigma^{-1}{(x-\mu)})
$$
特别地,假设二维随机变量的两个维度相互独立,此时协方差矩阵$\Sigma$是对角矩阵.
$$
f(x,y;\sigma)=\frac{1}{2\pi\sigma^2}\exp(-\frac{x^2+y^2}{2\sigma^2})
$$
以下是均值为0形式的高斯核符号说明	

|       符号        |                             说明                             |
| :---------------: | :----------------------------------------------------------: |
| \(G(x,y;\sigma)\) | 二维连续高斯核，定义为 \(\frac{1}{2\pi\sigma^2} \exp\left(-\frac{x^2 + y^2}{2\sigma^2}\right)\) |
| \(G(m,n;\sigma)\) |        离散高斯核，归一化后的核权重，近似采样自连续核        |
|    \(\sigma\)     |             高斯函数的标准差，控制滤波范围和强度             |
|       \(K\)       |  核的半径，通常取 \(\lceil 3\sigma \rceil\)，覆盖大部分能量  |
|     \(x, y\)      |                         连续空间坐标                         |
|     \(m, n\)      |               离散核索引，取值范围 \([-K, K]\)               |
|    \(I(i,j)\)     |          输入图像中第 \(i\) 行、第 \(j\) 列的像素值          |
|   $\hat I(i,j)$   |          对$I(i,j)$进行某种变换,这里变换是边界延拓           |
|    \(O(i,j)\)     |                  输出图像中对应位置的像素值                  |
|     \(H, W\)      |                       图像的高度和宽度                       |
|       \(S\)       |        归一化常数，为离散核权重总和，保证核权重和为 1        |

##### 高斯核(Gaussian Kernel)

>  高斯核($\text{Gaussian}\ \  \text{Kernel}$)是一个以高斯分布为权重函数的卷积核，用于对信号或**图像进行平滑模糊处理**。它在空间域中为径向对称、归一化的权重窗，满足最优的时频局部化和半群性质。离散高斯核是二维高斯概率密度函数的离散采样结果

##### 连续高斯核

**一维分布中连续高斯核**

定义:
$$
G(x) \;=\; \frac{1}{\sqrt{2\pi}\sigma}\;\exp\!\Bigl(-\frac{x^2}{2\,\sigma^2}\Bigr)
$$

说明：

- 归一化常数 \(\frac{1}{\sqrt{2\pi}\sigma}\) 确保 \(\int_{-\infty}^{\infty}G(x)\,\mathrm{d}x = 1\)  
- \(\sigma\) 为标准差，控制分布宽度  

**二维分布中连续高斯核**

定义:


$$
G(x,y) \;=\; \frac{1}{2\pi\,\sigma^2}\;\exp\!\Bigl(-\frac{x^2 + y^2}{2\,\sigma^2}\Bigr)
$$

说明：

- 二维情形可拆分为两个一维高斯核乘积  
- 归一化常数 \(\frac{1}{2\pi\,\sigma^2}\) 确保 \(\iint G(x,y)\,\mathrm{d}x\,\mathrm{d}y = 1\)  



##### 离散高斯核

**一维分布中离散高斯核**

定义(未截断):
$$
G[n] \;=\; \exp\!\Bigl(-\frac{n^2}{2\,\sigma^2}\Bigr)
\quad,\quad
C \;=\; \sum_{k=-\infty}^{\infty} \exp\!\Bigl(-\frac{k^2}{2\,\sigma^2}\Bigr)
\quad\Longrightarrow\quad
\bar G[n] = \frac{g[n]}{C}
$$

截断后(常取 \(K=\lceil 3\,\sigma\rceil\)):
$$
G[n] = \frac{\exp\!\bigl(\frac{-n^2}{2\sigma^2}\bigr)}
{\sum_{k=-K}^{K}\exp\!\bigl(-\frac{k^2}{2\sigma^2}\bigr)}\,,\quad n=-K,\dots,K
$$

说明：

- 截断半宽 \(K\) 确保对 \(3\sigma\) 以外区域权重忽略不会引入显著误差  
- 离散核在 \([-K,K]\) 上总和为 1  

**二维分布中离散高斯核**

定义(同理):
$$
G[m,n] = \exp\!\Bigl(-\frac{m^2+n^2}{2\,\sigma^2}\Bigr)
\quad,\quad
C = \sum_{i=-K}^{K}\sum_{j=-K}^{K}\exp\!\Bigl(-\frac{i^2+j^2}{2\,\sigma^2}\Bigr)
$$

$$
\bar G[m,n] = \frac{G[m,n]}{C}
\quad,\quad
m,n=-K,\dots,K
$$

说明：

- 二维截断窗口 \((2K+1)\times(2K+1)\)  (截取$3\sigma$区间或者其他大概率区间)
- 归一化后 \(\sum_{m=-K}^{K}\sum_{n=-K}^{K}\bar G[m,n]=1\)  
- 核可分离：\(\bar G[m,n]=\bar G[m]\cdot\bar G[n]\)  

##### 计算高斯核

在数字图像处理中，我们用大小为 \((2K+1)\times(2K+1)\) 的离散核截断离散高斯核(根据$3σ$原则):

1. 取核半径 \(K = \lceil3\sigma\rceil\)，保证 $>99\%$的质量保留。  
2. 计算未归一化的指数项  
   \[
   G'[m,n] = \exp\!\Bigl(-\frac{m^2 + n^2}{2\sigma^2}\Bigr),
     \quad m,n=-K,\dots,K.
   \]
3. 求和归一化  
   \[
   S = \sum_{m=-K}^{K}\sum_{n=-K}^{K}G'[m,n], 
     \quad
     G[m,n] = \frac{G'[m,n]}{S},
   \]
   保证 
   $$
   \sum_{m=-K}^{K}\sum_{n=-K}^{K}G[m,n]=1
   $$
> 注意$\lceil k\cdot\sigma\rceil$这里要上取整,否则$k\cdot\sigma<1$时候取整后高斯核大小为0,   $k$为保留的区域,通常为$6\sigma$或者$3\sigma$.

```cpp
double **GetGaussianKernel(double sigma, int domain)
{
    // 高斯核半径 (必须上取整以避免sigma*domain<1时核大小为0)
    int K = static_cast<int>(ceil(sigma * domain));
    double **kernel = new double *[2 * K + 1];
    if (!kernel)
    {
        cout << "Allocate memory error! " << "Line: " << __LINE__ << endl;
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < 2 * K + 1; i++)
    {
        kernel[i] = new double[2 * K + 1];
        if (!kernel[i])
        {
            cout << "Allocate memory error! " << "Line: " << __LINE__ << endl;
            exit(EXIT_FAILURE);
        }
    }
    // 未归一化Gaussian Kernel
    for (int i = -K; i <= K; i++)
        for (int j = -K; j <= K; j++)
            kernel[i + K][j + K] = exp(-(i * i + j * j) / (2 * sigma * sigma));
    double sum = 0;
    for (int i = 0; i < 2 * K + 1; i++)
        for (int j = 0; j < 2 * K + 1; j++)
            sum += kernel[i][j];
    for (int i = 0; i < 2 * K + 1; i++)
        for (int j = 0; j < 2 * K + 1; j++)
            kernel[i][j] /= sum; // 归一化
    return kernel;
}
```



##### 卷积(Convolution)


高斯核作为卷积核的卷积公式:
$$
\boxed{O(m, n) = \sum_{i=-K}^{K} \sum_{j=-K}^{K} I(m + i, n + j) \cdot G[i, j],\quad 0\leq m<H,0\leq n<W}
$$
说明

- 对应边界值需要额外延拓图像像素点,后面介绍延拓方法
- 表示的含义是遍历图像每个像素点,每个像素点为中心$(2K+1)*(2K+1)$的矩阵乘上权重(高斯核对应位置)累和即为当前像素点卷积计算后的值

> [!tip]
>
> 高斯核是可分离的,即$G(x,y)=\frac{1}{\sqrt{2\pi}\sigma}\exp(-\frac{x^2}{2\sigma^2})\cdot \frac{1}{\sqrt{2\pi}\sigma}\exp(-\frac{y^2}{2\sigma^2})=G(x)G(y)$,由上面可分离核性质图像对二维高斯核卷积只需先对一维高斯核的列向量卷积,再对行向量卷积$I=O\star K=O\star (G_y\cdot G_x)=O\star G_y \star G_x$

```cpp
void convolution(Mat image, double **GaussianKernel, int K)
{
    // 临时存储卷积结果,最好用Mat Kernel(size,size,CV_32FC1)存储.
    double **temp = new double *[image.rows];
    for (int i = 0; i < image.rows; i++)
    {
        temp[i] = new double[image.cols];
        if (!temp[i])
            cout << "Allocate memory error! " <<"Line: "<< __LINE__ << endl;
    }
    // 边界处理方式: 零填充(Zero padding) - 越界区域填充0
    for (int v = 0; v < 3; v++)
    {
        for (int i = 0; i < image.rows; i++)
        {
            for (int j = 0; j < image.cols; j++)
            {
                // convolution
                double sum = 0;
                for (int m = 0; m < 2 * K + 1; m++)
                    for (int n = 0; n < 2 * K + 1; n++)
                        sum += GaussianKernel[m][n] * ((i - K + m < 0 || j - K + n < 0 || i - K + m > image.rows - 1 || j - K + n > image.cols - 1) ? 0 : image.ptr<Vec3b>(i - K + m)[j - K + n][v]);
                temp[i][j] = sum;
            }
        }
        for (int i = 0; i < image.rows; i++)
            for (int j = 0; j < image.cols; j++)
                image.ptr<Vec3b>(i)[j][v] = static_cast<uchar>(temp[i][j]);
    }

    // 释放
    for (int i = 0; i < image.rows; i++)
        delete[] temp[i];
    delete[] temp;
}
```



##### 边界延拓

> 延拓是在卷积过程边界处理,由于卷积需要卷积核中心与当前计算像素点$(m,n)$重合,在边界的地方没有像素点,常用处理方法如下
>
> 设原图像为 $I(i,j)$，高斯核半径为$K$,对输出位置$(m,n)$,标准卷积需要访问 $(m+i,n+j)$, 其中$ i,j∈[−K,K],\quad i,j\in[-K,K]$. 若$(m+i,n+j)$越界,则根据填充模式定义扩展像素值 $\hat I(m+i,n+j)$

| 模式                           | 说明                                     | 优缺点                             |
| ------------------------------ | ---------------------------------------- | ---------------------------------- |
| 零填充（$\text{Zero}$）        | 在图像外围补零，超出区域恒为 0           | 实现简单；会在边缘产生暗环（伪影） |
| 边界复制（$\text{Replicate}$） | 把最边缘像素值复制到填充区域             | 边缘延续自然；易产生条带效应       |
| 对称延拓（$\text{Mirror}$）    | 对图像进行镜像反射扩展                   | 平滑过渡；在强结构处无条带或跳变   |
| 周期延拓（$\text{Circular}$）  | 当做环面，左缘补右缘像素，顶缘补底缘像素 | 保持频域连续；适用于周期性图像     |

**边界延拓公式**: 设访问位置为$(p,q)$,原始图像尺寸为$H \times W$

- $\text{Zero}$:
	$$
	\boxed{\hat I=\left\{\begin{array}{ll}
	I(p,q),&\quad 0\leq p<H,0\leq q<W\\
	0,&\quad \text{otherwise.}
	\end{array}\right.}
	$$

- $\text{Replicate}$:
	$$
	\boxed{\hat I=I(\text{clamp}(p,0,H-1),\text{clamp}(q,0,W-1))}
	$$
	$\text{其中}\text{clamp}(x,a,b)=
	\left\{\begin{array}{ll}
	a,&\quad x\leq a\\
	x,&\quad a<x\leq b\\
	b,&\quad x> b
	\end{array}\right.\quad\text{clamp}(x,a,b)\text{代表}x\text{将}x\text{映射到}[a,b]\text{中,且}x\text{在}[a,b]\text{外时,映射到最近的一个}a\ or\ b$

- $\text{Mirror}$:
	$$
	\boxed{\hat I=I(\text{mirror}(p,0,H-1),\text{mirror}(q,0,W-1))}
	$$
	$\text{其中}\text{mirror}(x,a,b)=\left\{\begin{array}{ll}a+|x-a|,&\quad x\leq a\\x,&\quad a<x\leq b\\b-|x-b|,&\quad x> b\end{array}\right.$

- $\text{Circular}$: (数学意义上的余数$r$满足,$p=qs+r,\quad 0\leq r<q$).
	$$
	\boxed{\hat I=I(p\mod H,q\mod W)}
	$$



$\text{Circular}$示例

```cpp
//对(m,n)像素点卷积
image.ptr<Vec3b>(((i-K+m)%image.rows+image.rows)%image.rows)[((j-K+n)%image.cols+image.cols)%image.cols][v]
```



延拓后卷积公式为:
$$
\boxed{O(m,n)=\sum_{i=-K}^K\sum_{j=-K}^K\hat I(m+i,n+j)G[i,j],\quad 0\leq m<H,0\leq n<W}
$$

##### 应用

1. 降低高斯噪声 (对椒盐噪声消除效果不好,椒盐噪声变化太突兀了,即使乘上权重矩阵也难让变化平缓,椒盐噪声通常用中值滤波降噪)
2. 高斯模糊



高斯模糊($\text{Mirror}$边界处理)

|                            Input                             |                            Output                            |
| :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![input_600_400](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251003225809768.png) | ![q9](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251003230154982.png) |

> 不难看出效果比池化平缓一些.



#### 中值滤波(Median Filter)

> 中值滤波通过对窗口取中位数作为当前像素值,中位数不受极端值影响,所以中值滤波对椒盐噪声去除效果显著,但是由于需要取中位数,需要对每个窗口内的像素点排序,计算量偏大.
>
> **时间复杂度**: $O(HW \cdot K^2 \log K)$ (每个像素点需要对$(2K+1)^2$个元素排序)

数学原理:(需要边界处理$\hat I(m,n)=\mathcal{T}(I(m,n)),\quad \mathcal{T}\text{为边界延拓}$)
$$
\boxed{O(m,n)=\text{median}(\hat I(m+i,n+j)),\quad 0\leq i<H,0\leq j<W.}
$$




```cpp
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
```

> PS: 用随机数函数随机生成椒盐噪点,生成$5\%$的噪点除噪效果如下

|                            Input                             |                            Output                            |
| :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![intput_noise](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251004120618401.png) | ![q10](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251004120626284.png) |





对比

| 项目           | 高斯滤波                 | 中值滤波                        |
| -------------- | ------------------------ | ------------------------------- |
| 类型           | 线性滤波器               | 非线性滤波器                    |
| 运算形式       | 加权平均（权重为高斯核） | 局部排序取中值                  |
| 数学表达       | 卷积：$∑\hat I⋅G$        | 中值：$\text{median}\{\hat I\}$ |
| 保边缘能力     | 中等（可模糊边缘）       | 强（能保留边缘结构）            |
| 抗椒盐噪声能力 | 弱                       | 强                              |

#### 均值滤波(Mean Filter)

> 不如高斯滤波

数学原理:(同上需要边界延拓)
$$
\boxed{O(m,n)=\frac{1}{(2K+1)^2}\sum_{i=-K}^K\sum_{j=-K}^{K}\hat I(m+i,n+j),\quad 0\leq i<H,0\leq j<W.}
$$

均值滤波卷积核是(盒式核)
$$
\boxed{\text{Kernel}_{2K+1}=\frac{1}{(2K+1)^2}
\begin{bmatrix}
1&1&1&\cdots&1\\
1&1&1&\cdots&1\\
1&1&1&\cdots&1\\
\vdots&\vdots&\vdots&\ddots&\vdots\\
1&1&1 &\cdots&1
\end{bmatrix}}
$$



|                            Input                             |                            Output                            |
| :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![input_600_400](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251004142937935.png) | ![q11](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251004143023036.png) |



#### 运动滤波(Motion Filter)

> 产生运动模糊的效果,深入的数学原理很复杂,此处没有尝试去手搓,直观理解就是与**一个对角矩阵卷积相当于朝某个方向拉伸,因为素值被“沿某条直线”平均 → 拉出拖影，模拟运动模糊**,而高斯模糊是向四周均匀拉伸,不会出现运动模糊的效果

数学原理:$0\leq i<H,0\leq j<W$
$$
\boxed{O(m,n)=\frac{1}{K^2}\sum_{i=-K}^K\sum_{j=-K}^{K}\hat I(m+i,n+j)h_\text{diagonal}(i+K,j+K),\quad h_\text{diagonal}=\frac{1}{2K+1}\begin{bmatrix}
1 & 0 & 0 & \cdots & 0 \\
0 & 1 & 0 & \cdots & 0 \\
0 & 0 & 1 & \cdots & 0 \\
\vdots & \vdots & \vdots & \ddots & \vdots \\
0 & 0 & 0 & \cdots & 1
\end{bmatrix}_{2K+1 \times 2K+1}}
$$
即卷积核为运动卷积核进行卷积运算



```cpp
void motionFilter(Mat image, int K)
{
    int size = 2 * K + 1;
    int *imageArr = new int[image.rows * image.cols];
    // Motion Kernel
    double *kernel = new double[size * size];
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            if (i == j)
                kernel[i * size + j] = 1.0 / size;
            else
                kernel[i * size + j] = 0;

    for (int v = 0; v < 3; v++)
    {
        for (int i = 0; i < image.rows; i++)
            for (int j = 0; j < image.cols; j++)
            {
                double sum = 0;
                for (int m = -K; m <= K; m++)
                    for (int n = -K; n <= K; n++)
                        sum += kernel[(m + K) * size + n + K] * image.ptr<Vec3b>(((m + i) % image.rows + image.rows) % image.rows)[((n + j) % image.cols + image.cols) % image.cols][v];
                imageArr[i * image.cols + j] = static_cast<int>(sum);
            }
        for (int i = 0; i < image.rows; i++)
            for (int j = 0; j < image.cols; j++)
                image.ptr<Vec3b>(i)[j][v] = imageArr[i * image.cols + j];
    }
    delete[] imageArr;
    delete[] kernel;
}
```



|                            Input                             |                            Ouput                             |
| :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![input_600_400](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251004152610549.png) | ![q12](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251004160219115.png) |



### 高通滤波

以下滤波都是边界检测相关,都需要先灰度化.

#### MAX-MIN滤波

> 本质上是一种**非线性滤波器**，常用于**边缘检测**和**特征增强**

数学原理:
$$
\boxed{O(m,n)=\max_{(i,j)\in \mathcal{W}_{(m,n)}} I(i,j)-\min_{(i,j)\in \mathcal{W}_{(m,n)}} I(i,j),\quad 0\leq i<H,0\leq j<W, \ \mathcal{W}_{(m,n)}中心为(m,n)半径为K的窗口}
$$
**应用**:

**边缘检测**

- 在平坦区域：像素值接近，$\max⁡≈\min⁡$，输出接近 0。
- 在边缘区域：存在明显亮/暗差异,$\max - \min$ 较大,输出高值 , 因此能有效检测图像的边缘和轮廓。

**局部对比度增强**

- 输出值反映邻域的强度变化幅度，相当于一种“局部对比度测度”。
- 在纹理或细节区域，响应较强，可以增强局部细节。

**特征提取**

- 常用于提取图像中的线条、纹理、边界等特征。
- 在计算机视觉中，它是一种简单的非线性特征算子。

**阴影/背景抑制**

- 在某些应用中（如背景减除），利用局部动态范围可以削弱大面积均匀区域的影响，突出结构。



```cpp
void maxMinFilter(Mat image, int K)
{
    int size = 2 * K + 1;
    int *imageArr = new int[image.cols * image.cols];
    int *sort = new int[size * size];
    for (int v = 0; v < 3; v++)
    {
        for (int i = 0; i < image.rows; i++)
            for (int j = 0; j < image.cols; j++)
            {
                for (int m = -K; m <= K; m++)
                    for (int n = -K; n <= K; n++)
                        sort[(m + K) * size + n + K] = image.ptr<Vec3b>(((m + i) % image.rows + image.rows) % image.rows)[((n + j) % image.cols + image.cols) % image.cols][v];
                qsort(sort, size * size, sizeof(int), compare);
                imageArr[image.cols * i + j] = sort[size * size - 1] - sort[0];
            }
        for (int i = 0; i < image.rows; i++)
            for (int j = 0; j < image.cols; j++)
                image.ptr<Vec3b>(i)[j][v] = imageArr[i * image.cols + j];
    }
    delete[] sort;
    delete[] imageArr;
}
```



|                            Input                             |                            Output                            |
| :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![input_600_400](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251004162826843.png) | ![q13](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251005162727071.png) |

#### 微分算子(Derivative Operator)

> [!tip]
>
> 下面几种算子都需要额外归到[0,255]区间的操作,通常是

##### Sobel滤波

> 给出Sobel卷积核计算公式,省略证明过程(不会证明)

设$\text{Sobel}$卷积核半径是$r$,($\text{Kernel Size=2r+1}$),一维平滑向量 $g$ 和导数向量 $d$ 定义为

平滑核: $g[i]=C_{2r}^i,\quad i=0,1,2,\cdots,2r$

差分核: $d[j]=(j-r)C_{2r}^j,\quad j=0,1,2,\cdots,2r$

根据需要的卷积核尺寸计算平滑向量和导数向量

- 计算水平方向梯度,进行垂直边缘检测: $\text{Kernel}=g^Td$
- 计算垂直方向梯度,进行水平边缘检测: $\text{Kernel}=d^Tg$

> PS: $G_x$是水平的梯度,实际上检测到的是垂直的边缘,$G_y$同理.

如$3*3$的$\text{Sobel}$卷积核:$g=[1,2,1],\quad d=[-1,0,1]$

$G_x=g^Td=\begin{bmatrix}-1&0&1\\-2&0&2\\-1&0&1 \end{bmatrix}$

$G_y=d^Tg=\begin{bmatrix}-1&-2&-1\\0&0&0\\1&2&1 \end{bmatrix}$



|                            Input                             |                     $\text{Output}:G_x$                      |                     $\text{Output}: G_y$                     |
| :----------------------------------------------------------: | :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![input_600_400](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251005102635149.png) | ![q15.1](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251005163003172.png) | ![q15.2](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251005163009093.png) |

##### Prewitt滤波

> 与Sobel卷积核计算类似,只不过平滑向量和梯度向量公式略有区别

平滑核: $g=[1,1,1,\cdots,1]$

差分核: $d[i]=i-r,\quad i=0,1,2,\cdots,2r$

如$3*3$的$\text{Prewitt}$卷积核:$g=[1,1,1],\quad d=[-1,0,1]$

$G_x=g^Td=\begin{bmatrix}-1&0&1\\-1&0&1\\-1&0&1 \end{bmatrix}$

$G_y=d^Tg=\begin{bmatrix}-1&-1&-1\\0&0&0\\1&1&1 \end{bmatrix}$

|                            Input                             |                     $\text{Output}:G_x$                      |                     $\text{Output}:G_y$                      |
| :----------------------------------------------------------: | :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![input_600_400](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251005104636375.png) | ![q16_x](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251005163108675.png) | ![q16_y](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251005163121669.png) |



##### Laplacian滤波

卷积核:
$$
\boxed {L = \begin{bmatrix} 0 & \cdots & 0 & 1 & 0 & \cdots & 0 \\ \vdots & & & \vdots & & & \vdots \\ 0 & \cdots & 0 & 1 & 0 & \cdots & 0 \\ 1 & \cdots & 1 & -4r & 1 & \cdots & 1 \\ 0 & \cdots & 0 & 1 & 0 & \cdots & 0 \\ \vdots & & & \vdots & & & \vdots \\ 0 & \cdots & 0 & 1 & 0 & \cdots & 0 \end{bmatrix}_{(2r+1)*(2r+1)}}
$$
**中心元素**: $L[r,r] = -4r$
 **十字位置**: $L[r,i] = L[i,r] = 1$ (当 $i \neq r$)
 **其他位置**: $L[i,j] = 0$



|                            Input                             |                            Output                            |
| :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![input_600_400](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251005110535850.png) | ![q17.8](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251005163148160.png) |

##### Emboss滤波

> Sobel是Emboss滤波特殊情况,Emboss有个$\theta$参数控制检测梯度变化的角度,可以检测出垂直于$\theta$方向的边缘

**Emboss核**: $$\boxed{E_{\theta} = \cos\theta \cdot G_x + \sin\theta \cdot G_y}$$

**其中**:

- $\theta$: 与$x$轴正方向的夹角(逆时针为正)
- $G_x$: 水平方向梯度核(检测垂直边缘)
- $G_y$: 垂直方向梯度核(检测水平边缘)



**水平梯度核**: $$G_x = g\ d_x^T$$

**垂直梯度核**: $$G_y = d_y \ g^T$$

**其中**:

- $g$: 平滑核(列向量,长度$2r+1$)
- $d_x$: 水平差分核(行向量,长度$2r+1$)
- $d_y$: 垂直差分核(列向量,长度$2r+1$)
- $r$: 核半径($r=1$时为$3 \times 3$核)

$\theta=0,\frac{\pi}{2},\quad d_x[i]=d_y^T[i]=(i-r)C_{2r}^i,\quad g[j]=C_{2r}^j$即为$\text{Sobel}$核



##### LoG滤波

> 先使用$\text{Gaussian Kernel}$卷积高斯模糊,再使用$\text{Laplacian}$卷积, $\text{LoG}$即高斯-拉普拉斯（$\text{Laplacian of Gaussian}$）的缩写，使用高斯滤波器使图像平滑化之后再使用拉普拉斯滤波器使图像的轮廓更加清晰.为了防止拉普拉斯滤波器计算二次微分会使得图像噪声更加明显，所以我们首先使用高斯滤波器来抑制噪声,下面公式证明略


$$
\boxed{\mathrm{LoG}(x, y) = -\dfrac{1}{\pi \sigma^{4}}\left[1 - \dfrac{x^{2} + y^{2}}{2\sigma^{2}}\right]e^{-\dfrac{x^{2} + y^{2}}{2\sigma^{2}}}}
$$

> [!tip]
>
> $\text{LoG}$滤波器原理是先进行$\text{Gaussican}$核平滑,再进行$\text{Laplacian}$核卷积,即:$I=O*G*L$,由于卷积满足结合律,故可以先$G*L$卷积再与输入图片卷积,带入理论公式精确计算得到$\text{LoG}$核计算公式,类似$\text{Gaussian Kernel}$ , $\text{取}\sigma=1,\text{取核半径} K=\lceil 3\sigma \rceil=3$







##### 对比

| 算子          | 类型                  | 输出意义                     | 噪声鲁棒性     | 典型核尺寸       | 适用场景与优势                                               |
| ------------- | --------------------- | ---------------------------- | -------------- | ---------------- | ------------------------------------------------------------ |
| **Sobel**     | 一阶导数 + 二项式平滑 | 梯度分量 $G_x,G_y$幅值与方向 | 中等（有平滑） | $3×3$ 或 $5×5$   | 最常用边缘检测算子；方向信息明确；适合做非极大值抑制与边缘细化。 |
| **Prewitt**   | 一阶导数 + 均匀平滑   | $G_x,G_y$方向与强度          | 较弱（无权重） | $3×3$ 或 $5×5$   | 实现简单；适合快速处理；方向信息保留但抗噪性差于 $\text{Sobel}$ |
| **Laplacian** | 二阶导数（中心差分）  | 二阶响应,零交叉检测          | 差（极敏感）   | $3×3$ 或$5×5$    | 各向同性；适合检测尖锐边缘；需配合高斯平滑使用以抑制噪声。   |
| **LoG**       | 高斯平滑 + 二阶导数   | 二阶响应,尺度可调            | 强（因平滑）   | $k ≈ 2*⌈3σ⌉ + 1$ | 多尺度边缘检测；适合斑点、纹理检测；比 $\text{Laplacian}$ 更鲁棒。 |
| **Emboss**    | 一阶方向性组合        | 浮雕感,亮暗方向响应          | 取决于平滑 $g$ | 可分离 $g,d$ 核  | 视觉增强；艺术化处理；强调方向性变化而非精确边缘定位。       |



## 直方图(Histogram)

### 归一化(Normalization)

> 直方图归一化是将像素强度值的范围更改为新的所需范围的过程。其主要目的是通过拉伸现有像素值来提升图像的亮度和对比度，以充分发挥显示器的潜力,最常见的方法是**线性归一化**,将每个强度的值从$[a,b]$范围放缩到$[c,d]$范围: 计算原理的位置处于总长度的比例,再乘上新范围的长度即为新位置距离最小值点的距离.  取$c=0,d=1$即为归到$[0,1]$的归一化.

归一化公式:
$$
\boxed{\text{NewPixel}= 
\frac{\text{OldPixel}−\text{OldMin}}
{\text{OldMax}−\text{OldMin}}
​
 ×(\text{NewMax}−\text{NewMin})+\text{NewMin}}
$$

- $\text{OldPixel}$: 像素的原始强度值

- $\text{OldMin OldMax}$原始图像中的最小和最大强度值

- $\text{NewMin NewMax}$输出图像所需的最小和最大强度值(例如0和255)



> [!warning]
>
> 直方图归一化是对强度取值范围变换,统计最大值和最小值的时候统计的是**最大为不为0和最小不为0**的强度.(不是直方图纵坐标)



### 均值&方差

> 改变直方图均值方差为指定值

数学公式: (前后均值为$x,x'$,前后方差为$s,s'$)
$$
\boxed{x_{out}=\frac{s'}{s}(x_{in}-x)+x'}
$$




### 均衡化(Equalization)

> 直方图均衡化是一种图像处理技术，它通过分散最常见的像素强度值来自动提高对比度。它对于增强褪色、过暗或色调范围狭窄的图像特别有用,最常用的作用就是提高对比度,**均衡化后每个强度出现概率是相等的,用这个条件来求出映射$T$**

均衡化实际上是对图像像素点$r$映射到$s=T(r)$,其中映射后到图像需要满足每个像素点出现的频率都相等,使得图像概率密度函数($\text{PDF}$)变得平坦.

下面推导均衡化公式:(需要找到映射关系$s=T(r)$且$\text{PDF}$为均匀分布)

设前后图像概率分布函数图像为$F_r(r),F_s(s)$,概率密度函数$P_r(r),P_s(s)$,其中随机变量$S,R\quad s.t.\ S=T(R)$.   $T$严格单调

有$F_s(s)=P(S\leq s)=P(T(R)\leq s)=P(R\leq T^{-1}(s))=F_r(T^{-1}(s))$,两边同时关于$s$微分: $\frac{dF_s(s)}{ds}=\frac{dF_r(T^{-1}(s))}{ds}$即
$$
P_s(s)=P_r(r)|\frac{dr}{ds}|
$$
在均衡化后分布强度范围为$[0,L-1]$(可以与原图像不同,自定义),期望$P_s(s)=\frac{1}{L-1}$,带入上式$\frac{1}{L-1}=P_r(r)\frac{dr}{ds}$解微分方程有
$$
s=(L-1)\int_{0}^{r}P_r(\omega)d\omega
$$
离散形式为:
$$
\boxed{s_k=\text{Round}\{(L-1)\sum_{i=0}^{k}P_r(k)\}=\text{Round}\{\frac{(L-1)\sum_{i=0}^kn_i}{N}\}=\text{Round}\{(L-1)\text{CDF}\}}\\\quad k=0,1,2,\cdots,L-1. \quad \text{Round}\text{表示四舍五入},\quad N\text{表示像素总数},\quad \text{CDF表示累积分布函数(离散化分布函数)}
$$

> [!tip]
>
> 即使原像素点取值不是$[0,L-1]$,带入上述公式均衡化后还是会归类到$[0,L-1]$,证明如下:
>
> 假设原图是$[\min,\max]$,带入上述推导过程有: $P_s(s)=P_r(r)|\frac{dr}{ds}|\Rightarrow s=(\max-\min)\int_{\min}^{\max}P_r(\omega)d\omega$离散化后: $s_k=\text{Round}\{\frac{(\max-\min)\sum_{i=\min}^{k}n_i}{N}\}\xRightarrow{\text{Normalization}}s_k=\text{Round}\{\frac{(\max-\min)\sum_{i=\min}^{k}n_i}{N\cdot (\max-\min)}\cdot(L-1)\}=\text{Round}\{\frac{(L-1)\sum_{i=\min}^kn_i}{N}\}$

|                            Input                             |                            Output                            |
| :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![q23.2](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251008172532311.png) | ![q23.1](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251008172537827.png) |

> 连续理论推导中$P_r(r)$是均匀分布,但是在离散中不一定.

![image-20251008210552293](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251008210552401.png)

```cpp
//使用Opencv equalizeHist函数均衡化
cv::equalizeHist(image,result)
```



## 插值(Interpolation)

### 最邻近插值(Nearest-neighbor Interpolation)

> 对图像放大缩小的方法,比较粗糙,直接取临近的像素点插入

数学公式:
$$
\boxed{O(x,y)=I([k\cdot x],[k\cdot y]),\quad \text{其中}k是新图与原图比例}
$$
比如将图像放大两倍取$k=2$,缩小为$\frac{1}{3}$,取$k=\frac{1}{3}$







### [双线性插值(Bilinear interpolation)](https://en.wikipedia.org/wiki/Bilinear_interpolation)

> 双线性插值是图片上采样(upsampling)和下采样(downsampling)的其中一种方法(图片放大与缩小),其原理是在取定一个矩形的四个顶点,认为矩形内部点的像素值由顶点线性变化计算的.

![undefined](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251009080928425.png)

数学原理: (应当在三维空间考虑: $x,y,f(x,y)$)  $f(x,y)$表示图像$(x,y)$处像素值

图像设某矩形四个顶点坐标为$Q_{11}(x_1,y_1,f(x_1,y_1)),Q_{12}(x_2,y_1,f(x_2,y_1),Q_{21}(x_1,y_2,f(x_1,y_2),Q_{22}(x_2,y_2,f(x_2,y_2)$

设矩形内部插值点为$P(x,y)$,假设矩形内部像素点变化是线性的.

由$Q_{11},R_1,Q_{21}$三点共线:
$$
\overrightarrow{Q_{11}R_1}=\lambda_1 \overrightarrow{R_1Q_{21}}
$$


由$Q_{12},R_2,Q_{22}$三点共线
$$
\overrightarrow{Q_{12}R_2}=\lambda_2 \overrightarrow{R_1Q_{22}}
$$


由$R_1,P,R_2$三点共线
$$
\overrightarrow{R_2P}=\lambda_3 \overrightarrow{PR_2}
$$
带入可得:
$$
f(x,y_1)=\frac{x_2-x}{x_2-x_1}f(x_1,y_1)+\frac{x-x_1}{x_2-x_1}f(x_2,y_1)\\
f(x,y_2)=\frac{x_2-x}{x_2-x_1}f(x_1,y_2)+\frac{x-x_1}{x_2-x_1}f(x_2,y_2)\\
f(x,y)=\frac{y_2-y}{y_2-y_1}f(x,y_1)+\frac{y-y_1}{y_2-y_1}f(x,y_2)\\
$$
整理得:
$$
\boxed{f(x,y)=\frac{1}{(x_2-x_1)(y_2-y_1)}\begin{bmatrix}x_2-x & x-x_1	 \end{bmatrix} \begin{bmatrix}f(x_1,y_1) & f(x_1,y_2)\\ f(x_2,y_1) & f(x_2,y_2)\end{bmatrix}\begin{bmatrix}y_2-y\\ y-y_1\end{bmatrix}}
$$


实际处理中输入图像$I$,输出图像$O$,双线性插值计算$O(x,y)$还需要矩形的四个点的坐标,做法如下:

1. 计算比例: $x_\text{ratio}=O_\text{width}/I_\text{width},y_\text{ratio}=O_\text{higth}/I_\text{higth}$

2. 将$(x,y)$映射回$I$,保留浮点数: $(x',y')=(x/x_\text{ratio},y/y_\text{ratio})$.

3. 上下取整找到原图像矩形四个点的坐标,可以得到四点的像素值

	$(\lfloor x'\rfloor,\lfloor y'\rfloor),\lfloor x'\rfloor,\lceil y'\rceil),\lceil x'\rceil,\lfloor y'\rfloor),\lceil x'\rceil,\lceil y'\rceil)$

4. 乘回倍率即为输出图像中四个点的坐标

5. 将上面四个点在输出图像的坐标和像素值代入插值公式



### [双三次插值(Bicubic Interpolation)](https://en.wikipedia.org/wiki/Bicubic_interpolation)

> 略,见链接, 调用`resize`函数即可





### OpenCV实现

```cpp
void cv::resize(
    InputArray src,       // 原图像
    OutputArray dst,      // 输出图像
    Size dsize,           // 目标尺寸（宽，高）
    double fx = 0,        // 水平方向缩放因子
    double fy = 0,        // 垂直方向缩放因子
    int interpolation = INTER_LINEAR // 插值方法 默认双线性插值
);
```

`interpolation`可选值:

- 最近邻插值: `INTER_NEAREST`
- 双线性插值:`INTER_LINEAR`
- 双三次插值:`INTER_CUBIC`
- 像素区域重采样:`INTER_AREA`
- 精确双线性插值: `INTER_LINEAR_EXACT`





## 仿射(Affine)

> 这部分高等代数学过,需要注意的是基的变换总是把原点变换到原点,所以只能伸缩和旋转,平移变换改变原点位置,需要基变换后还需平移,但可以**用齐次坐标统一用一个矩阵表示**

如平移:(原坐标的齐次坐标左乘一个初等矩阵与初等变换等价,恰好用齐次系数1进行初等变换,可以得到平移后的坐标)
$$
\begin{bmatrix} x'\\y'\\1\end{bmatrix}=\begin{bmatrix}1&0&t_x\\0&1&t_y\\0&0&1 \end{bmatrix} \begin{bmatrix} x\\y\\1\end{bmatrix}
$$
使用齐次坐标即可用一个矩阵表示完整的仿射变换
$$
\boxed{\begin{bmatrix} x'\\y'\\1\end{bmatrix}=T \begin{bmatrix} x\\y\\1\end{bmatrix},\quad \text{其中}T\text{是}3\times 3\text{仿射变换矩阵}}
$$
旋转矩阵:($\theta$表示逆时针旋转角度.)
$$
T=\begin{bmatrix}\cos\theta&-\sin\theta&0\\\sin\theta&\cos\theta&0\\0&0&1 \end{bmatrix}
$$
平移:

|                            Input                             |                            Output                            |
| :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![input_600_400](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251009144111473.png) | ![affine](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251009144132175.png) |



旋转:

|                            Input                             |                            Output                            |
| :----------------------------------------------------------: | :----------------------------------------------------------: |
| ![input_600_400](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251009183216080.png) | ![affine](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251009183222078.png) |

> [!warning]
>
> 在有上面仿射坐标公式基础上,在具体代码实现的时候注意需要反过来使用,即$T^{-1}\begin{bmatrix} x'\\y'\\1\end{bmatrix}=\begin{bmatrix} x\\y\\1\end{bmatrix}$,因为我们是新创建一个矩阵`Output`将计算得到的像素点填入,而矩阵中$(x',y')$位置的像素点是从原图像得到的,我们需要通过$(x',y')$反推原图像像素点的坐标,即$\boxed{\begin{bmatrix} x\\y\\1\end{bmatrix}=T^{-1}\begin{bmatrix} x'\\y'\\1\end{bmatrix}}$,这种方案可以避免输出图像出现断点,下面举例说明.

```cpp
//正确方式-遍历output每一个像素点找到input对应值
int main()
{
    Mat image=imread("./input.png");
    Mat output(image.rows,image.cols,image.type());
    for(int dim=0;dim<3;dim++)
        for(int i=0;i<image.rows;i++)
            for(int j=0;j<image.cols;j++)
                output.ptr<Vec3b>(i)[j][dim]=0.6*i+0.8*j>=0 && 0.6*i+0.8*j<image.rows && 
                -0.8*i+0.6*j>=0 && -0.8*i+0.6*j<image.cols?image.ptr<Vec3b>(static_cast<int>(0.6*i+0.8*j))[static_cast<int>(-0.8*i+0.6*j)][dim]:0;
    imwrite("./output.png",output);
    return 0;
}
```



```cpp
//错误做法-遍历input图像将旋转后的坐标和像素填入output,导致会出现黑点如下
int main()
{
    Mat image=imread("./input.png");
    Mat output(image.rows,image.cols,image.type());
    for(int dim=0;dim<3;dim++)
        for(int i=0;i<image.rows;i++)
            for(int j=0;j<image.cols;j++)
                0.6*i-0.8*j>=0 && 0.6*i-0.8*j<image.rows && 0.8*i+0.6*j<image.cols?output.ptr<Vec3b>(static_cast<int>(0.6*i-0.8*j))[static_cast<int>(0.8*i+0.6*j)][dim]=image.ptr<Vec3b>(i)[j][dim]:0;
    imwrite("./output.png",output);
    return 0;
}
```

![affine](https://gitee.com/hulu135289/Typora/raw/master/img-mac/20251009190629977.png)







**==Links:==**

[齐次坐标 - 维基百科 --- Homogeneous coordinates - Wikipedia](https://en.wikipedia.org/wiki/Homogeneous_coordinates)

[变换矩阵 - 维基百科 --- Transformation matrix - Wikipedia](https://en.wikipedia.org/wiki/Transformation_matrix)





## Canny算子[^2]

> 在上面滤波基础上检测边缘,**先对输入的图像灰度化**才能进行后续处理

### 低通滤波平滑处理

先选择合适低通滤波对原始图像平滑,一般选择高斯核,对于特定的噪声可以选择其他滤波器,比如椒盐噪声使用中值滤波,或者选择自适应滤波器,第一步通过滤波器对图像预处理
$$
\boxed{\text{Kernel}[m,n]=\frac{1}{2\pi\sigma^2}\exp(-\frac{m^2+n^2}{2\sigma^2})}
$$


### 高通滤波加强边缘

一般使用$\text{Sobel}$滤波器,使用水平核$G_x$和垂直核$G_y$分别对图像卷积,得到水平和垂直方向梯度$M_x,M_y$,利用公式$M(x,y)=\sqrt{M_x^2(x,y)+M_y^2(x,y)},\theta(x,y)=\arctan2\frac{M_y(x,y)}{M_x(x,y)}$计算梯度值和梯度角,注意这里使用的不是反正切[Link](https://en.wikipedia.org/wiki/Atan2)
$$
G_x=g^Td,\quad G_y=d^Tg,\quad \text{其中}g,d为2r+1维行向量\\
g[i]=C_{2r}^i,\quad i=0,1,2,\cdots,2r\\
d[j]=(j-r)C_{2r}^j,\quad j=0,1,2,\cdots,2r
$$


对$\theta(x,y)$分类:(分类规则将$\theta$归类到最近的$0\degree,45\degree,90\degree,135\degree$所在直线)
$$
\boxed{\theta’=
\begin{cases}
0\degree&\text{if }\theta\in(-22.5\degree,22.5\degree]\\
45\degree&\text{if }\theta\in(-157.5\degree,-112.5\degree]\cup(22.5\degree,67.5\degree]\\
90\degree&\text{if }\theta\in(-112.5\degree,-67.5\degree]\cup(67.5\degree,112.5\degree]\\
135\degree&\text{if }\theta\in(-67.5\degree,-22.5\degree)\cup(112.5\degree,157.5\degree]\\

\end{cases}}
$$


### 非极大值梯度抑制

上面一步对梯度分类后分别代表四个方向(上下,左右,$45\degree$倾斜和$135\degree$倾斜),判断每个像素在这个方向上是否为极大值(与该方向上的相邻两个梯度比较,均大于则为极大值,将非极大值的梯度赋值为0即为**抑制梯度**)





### 双阈值二值化处理









[^1]: 此处使用系数$k$,因为需要将高斯核归一化,$k$是归一化系数,对一维高斯核和二维高斯核归一化是等价的: $\sum_{i=0}^m\sum_{j=0}^nK[i,j]=\sum_{i=0}^m\sum_{j=0}^nK[i][j]=\sum_{i=0}^mK[i]\cdot\sum_{j=0}^nK[j],\text{设二维高斯核归一化系数为}k^2,\text{归一化后}\frac{1}{k^2}\cdot GG^T=\frac{1}{k}G\cdot \frac{1}{k}G^T$.

[^2]: 参考https://pdf.hanspub.org/pm2024145_161252398.pdf

