#include <stdio.h>
#include <opencv2/core/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace cv;

const int HIST_IMG_HEIGHT = 400;

struct contextStruct { // define a struct to pass as the user data for on mouse clicks
	Mat img; 
	Mat hist;
	Mat img_thresholded;
	double otsu_thresh;
	int user_thresh;
} context;

void createHistogram(Mat& img, Mat& hist, double otsu_thresh, int user_threshold = -1) {
	long counts[256] = {}; // zeroed array
	int thickness = 2;

	for (int row = 0; row < img.rows; row++) {
		for (int col = 0; col < img.cols; col++) {
			counts[(int)img.at<uchar>(row, col)]++; // counts[pixel greyscale value] += 1
		}
	}

	long max_count = *std::max_element(counts, counts + 256);
	int height;

	hist = Mat(400, 512, CV_8UC1, 255); // empty white image for histogram

	for (int mult = 0; mult < 3; mult++) { // define and draw grid lines (1/4  1/2  3/4)
		Point p1(128 + (mult * 128), 0);
		Point p2(128 + (mult * 128), HIST_IMG_HEIGHT);
		line(hist, p1, p2, Scalar(230), thickness);
	}

	for (int idx = 0; idx < 256; idx++) {
		height = (int)((counts[idx] / (double)max_count) * HIST_IMG_HEIGHT); // need to normalise
		Point bottom(idx * 2, HIST_IMG_HEIGHT);
		Point top(idx * 2, HIST_IMG_HEIGHT - height); // create lines to draw
		line(hist, bottom, top, Scalar(0), thickness); // draw said lines
	}

	// draw the line where otsu calculated the threshold
	line(hist, Point((int)otsu_thresh*2, 0), Point((int)otsu_thresh*2, HIST_IMG_HEIGHT), Scalar(200), thickness/2);
	if (user_threshold >= 0) {
		line(hist, Point(user_threshold, 0), Point(user_threshold, HIST_IMG_HEIGHT), Scalar(100), thickness / 2);
	}
}

// adapted from https://learnopencv.com/mouse-and-trackbar-in-opencv-gui/
void onClick(int action, int x, int y, int flags, void* userdata) {
	if (action == EVENT_LBUTTONDOWN){
		auto* context = static_cast<contextStruct*>(userdata); // retrieve struct

		threshold(context->img, context->img_thresholded, x/2, 255, THRESH_BINARY);
		cv::namedWindow("Image Thresholded", cv::WINDOW_NORMAL);
		cv::imshow("Image Thresholded", context->img_thresholded);

		createHistogram(context->img, context->hist, context->otsu_thresh, x);

		namedWindow("Histogram", WINDOW_NORMAL);

		imshow("Histogram", context->hist);

		context->user_thresh = (int)x/2;
	}
}

int main(int argc, char* argv[]) {
	Mat img;
	Mat img_thresholded;
	Mat hist;

	std::string input_filename = "motorway.png";

	img = imread(input_filename, IMREAD_GRAYSCALE);

	input_filename.resize(input_filename.length() - 4); // remove file extension

	double otsu_thresh = threshold(img, img_thresholded, 0, 255, THRESH_BINARY | THRESH_OTSU);

	context.img = img;
	context.otsu_thresh = otsu_thresh;

	cv::namedWindow("Image Thresholded", cv::WINDOW_NORMAL);
	cv::imshow("Image Thresholded", img_thresholded);

	createHistogram(img, hist, otsu_thresh);

	namedWindow("Histogram", WINDOW_NORMAL);

	imshow("Histogram", hist);

	context.hist = hist;
	context.img_thresholded = img_thresholded;

	setMouseCallback("Histogram", onClick, &context); // pass the struct as well
	int key = waitKey(0);
	if (key == 115) { // if key == ascii 's', save thresholded image and histogram
		std::string hist_filename = input_filename + "_histogram.png";
		std::string thresh_filename = input_filename + "_" + std::to_string(context.user_thresh) + "_threshold.png";
		imwrite(hist_filename, context.hist);
		imwrite(thresh_filename, context.img_thresholded);
		printf("\n\nOtsu's method tried to use threshold %d\n\n", (int)context.otsu_thresh);
	}
	return 0;
}
