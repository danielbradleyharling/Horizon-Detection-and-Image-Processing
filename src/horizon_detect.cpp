#include <stdio.h>
#include <cmath>
#include <opencv2/core/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

using namespace cv;

// polynomial regression function
std::vector<double> fitPoly(std::vector<cv::Point> points, int n) { 
    int nPoints = points.size();
    std::vector<float> xValues = std::vector<float>();
    std::vector<float> yValues = std::vector<float>();

    for (int i = 0; i < nPoints; i++) {
        xValues.push_back(points[i].x);
        yValues.push_back(points[i].y);
    }

    std::vector<std::vector<double>> matrixSystem(n + 1, std::vector<double>(n + 2));
    for (int row = 0; row < n + 1; row++) {
        for (int col = 0; col < n + 1; col++) {
            matrixSystem[row][col] = 0;
            for (int i = 0; i < nPoints; i++)
                matrixSystem[row][col] += pow(xValues[i], row + col);
        }

        matrixSystem[row][n + 1] = 0;
        for (int i = 0; i < nPoints; i++)
            matrixSystem[row][n + 1] += pow(xValues[i], row) * yValues[i];
    }

    std::vector<double> coeffVec(n + 2);

    for (int i = 0; i <= n - 1; i++)
        for (int k = i + 1; k <= n; k++) {
            double t = matrixSystem[k][i] / matrixSystem[i][i];

            for (int j = 0; j <= n + 1; j++)
                matrixSystem[k][j] = matrixSystem[k][j] - t * matrixSystem[i][j];
        }

    for (int i = n; i >= 0; i--) {
        coeffVec[i] = matrixSystem[i][n + 1];
        for (int j = 0; j <= n + 1; j++)
            if (j != i)
                coeffVec[i] = coeffVec[i] - matrixSystem[i][j] * coeffVec[j];

        coeffVec[i] = coeffVec[i] / matrixSystem[i][i];
    }

    std::vector<double> result = std::vector<double>();
    for (int i = 0; i < n + 1; i++)
        result.push_back(coeffVec[i]);
    return result;
}


cv::Point pointAtX(std::vector<double> coeff, double x) 
{
    double y = 0;
    for (int i = 0; i < coeff.size(); i++)
        y += pow(x, i) * coeff[i];
    return cv::Point(x, y);
}

struct params_struct { // easier to tweak here
    int kernel_size = 5;
    int Short = 18;
    float slope = 0.7f;
    int degree = 1;
    double rho = 1;
    double theta = CV_PI / 180;
    int Hough_thresh = 130;
    double canny_thresh_low = 0;
    double canny_thresh_high = 100;
    int thickness = 2;
} params;

int main(int argc, char* argv[]) {
	Mat img, img_colour;
	Mat blurred, edges; // for blurred and canny edge image

	std::string input_filename = "horizon3.jpg";

	img = imread(input_filename, IMREAD_GRAYSCALE);
    img_colour = imread(input_filename);

    Mat hough = img_colour.clone();
    Mat hough_no_short_lines = img_colour.clone();
    Mat hough_filtered = img_colour.clone();

	blur(img, blurred, Size(params.kernel_size, params.kernel_size)); // apply blur with 5x5 kernel to reduce noise/ fake edges

	Canny(blurred, edges, params.canny_thresh_low, params.canny_thresh_high);

	std::vector<Vec4i> lines; // to hold lines from Hough (line segments)
    std::vector<Point> hough_points; // use this to draw the lines

	HoughLinesP(edges, lines, params.rho, params.theta, params.Hough_thresh);

	std::vector<Point> filtered_lines; // no short lines or verticle ones
    std::vector<Point> no_short_lines;

	for (Vec4i segment : lines) { // filter
		int x_0 = segment[0];
		int y_0 = segment[1];
		int x_1 = segment[2];
		int y_1 = segment[3];
        hough_points.push_back(Point(x_0, y_0));
        hough_points.push_back(Point(x_1, y_1));
		double pythag = pow((pow((x_1 - x_0), 2) + pow((y_1 - y_0), 2)), 0.5);
		if (pythag <= params.Short) { // dont include short lines
			continue;
		}
        no_short_lines.push_back(Point(x_0, y_0));
        no_short_lines.push_back(Point(x_1, y_1));
		if (abs((double)(y_1 - y_0) / (x_1 - x_0)) > params.slope) { // dont include verticle lines
			continue;
		}
		filtered_lines.push_back(Point(x_0, y_0));
        filtered_lines.push_back(Point(x_1, y_1));
	}

    cv::polylines(hough, hough_points, false, cv::Scalar(0, 255, 0), params.thickness);
    cv::polylines(hough_no_short_lines, no_short_lines, false, cv::Scalar(0, 255, 0), params.thickness);
    cv::polylines(hough_filtered, filtered_lines, false, cv::Scalar(0, 255, 0), params.thickness);

    std::vector<double> polynomial = fitPoly(filtered_lines, params.degree);
    
    std::vector<Point> points_to_draw;

    for (int x = 0; x < img.cols; x++) { // determine y coords
        points_to_draw.push_back(pointAtX(polynomial, x));
    }

    cv::polylines(img_colour, points_to_draw, false, cv::Scalar(0, 255, 0), params.thickness); // draw the horizon curve

	namedWindow("Image", WINDOW_NORMAL);

	imshow("Image", img_colour);

    input_filename.resize(input_filename.length() - 4);

    // save all the images
    std::string drawn_horizon_filename = input_filename + "_drawn_horizon.png"; // img_colour
    std::string canny_filename = input_filename + "_canny_edges.png"; // edges
    std::string hough_filename = input_filename + "_hough_edges.png"; // hough
    std::string hough_no_short_filename = input_filename + "_hough_no_short_lines.png"; // hough_no_short_lines
    std::string hough_filtered_filename = input_filename + "_hough_filtered.png"; // hough_filtered

    imwrite(drawn_horizon_filename, img_colour);
    imwrite(canny_filename, edges);
    imwrite(hough_filename, hough);
    imwrite(hough_no_short_filename, hough_no_short_lines);
    imwrite(hough_filtered_filename, hough_filtered);

	waitKey(0); 

	return 0;
}
