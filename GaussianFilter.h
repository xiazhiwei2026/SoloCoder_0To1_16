#ifndef GAUSSIANFILTER_H
#define GAUSSIANFILTER_H

#include <opencv2/opencv.hpp>
#include <vector>

class GaussianFilter
{
public:
    GaussianFilter();
    ~GaussianFilter();

    static cv::Mat apply2DGaussianFilter(const cv::Mat& src, int kernelSize, double sigma);
    static cv::Mat applySeparableGaussianFilter(const cv::Mat& src, int kernelSize, double sigma);
    static cv::Mat computeDifference(const cv::Mat& img1, const cv::Mat& img2);

private:
    static std::vector<double> create1DGaussianKernel(int kernelSize, double sigma);
    static cv::Mat create2DGaussianKernel(int kernelSize, double sigma);
    static cv::Mat apply1DFilterRow(const cv::Mat& src, const std::vector<double>& kernel);
    static cv::Mat apply1DFilterCol(const cv::Mat& src, const std::vector<double>& kernel);
    static cv::Mat apply2DFilter(const cv::Mat& src, const cv::Mat& kernel);
};

#endif // GAUSSIANFILTER_H
