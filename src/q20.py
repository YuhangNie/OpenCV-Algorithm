import cv2
import numpy as np
import matplotlib.pyplot as plt

image = cv2.imread("/Users/dawn/CS/Code/Project-opencv/data/q23.1.png")
plt.hist(image.ravel(), bins=256, rwidth=0.8, range=(0, 255))
plt.savefig("/Users/dawn/CS/Code/Project-opencv/data/q20.png")
plt.title("Output")
plt.show()