# Horizon Detection and Image Processing


This small project was an extension for what I have studied on my computer graphics module at university. The report begins with an implementation of a grey scale histogram for which in the next section we use to try and threshold images to make desired results clearer. In the final section, an algorithm using Canny edges and Hough lines is produced to detect and render a horizon on the inputted image. In doing this, I have strengthened my knowledge in computer graphics pipelines, in using OpenCV and of course, in practical C++.

# Visual Results - Horizon Detection

![alt text](https://github.com/danielbradleyharling/Horizon-Detection-and-Image-Processing/blob/main/images/horizon1_drawn_horizon.png "Horizon Detection Demonstration")

![alt text](https://github.com/danielbradleyharling/Horizon-Detection-and-Image-Processing/blob/main/images/horizon3_drawn_horizon.png "Horizon Detection Demonstration")


The images above shows the final detected horizon rendered onto the input image after Canny edge detection, Hough line extraction, filtering, and polynomial regression.

# Files

For any curious reader, below is the recommended reading order.

| File | Description                |
| :-------- | :------------------------- |
| `OpenGL_Project_Report.pdf` | A report containing the descriptions of the code used along with multiple examples. |
| `threshold.cpp`| The C++ script to generate grey scale histograms with interactive thresholding. |
| `horizon_detect.cpp` | The C++ script to detect a horizon from an input image and render the horizon line. |

