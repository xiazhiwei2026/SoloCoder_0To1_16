#include "GaussianFilter.h"
#include <cmath>
#include <algorithm>

GaussianFilter::GaussianFilter()
{
}

GaussianFilter::~GaussianFilter()
{
}

std::vector<double> GaussianFilter::create1DGaussianKernel(int kernelSize, double sigma)
{
    std::vector<double> kernel(kernelSize);
    int center = kernelSize / 2;
    double sum = 0.0;

    for (int i = 0; i < kernelSize; ++i) {
        double x = i - center;
        kernel[i] = std::exp(-(x * x) / (2 * sigma * sigma));
        sum += kernel[i];
    }

    for (int i = 0; i < kernelSize; ++i) {
        kernel[i] /= sum;
    }

    return kernel;
}

cv::Mat GaussianFilter::create2DGaussianKernel(int kernelSize, double sigma)
{
    cv::Mat kernel(kernelSize, kernelSize, CV_64F);
    int center = kernelSize / 2;
    double sum = 0.0;

    for (int i = 0; i < kernelSize; ++i) {
        for (int j = 0; j < kernelSize; ++j) {
            double x = i - center;
            double y = j - center;
            kernel.at<double>(i, j) = std::exp(-(x * x + y * y) / (2 * sigma * sigma));
            sum += kernel.at<double>(i, j);
        }
    }

    kernel /= sum;
    return kernel;
}

cv::Mat GaussianFilter::apply1DFilterRow(const cv::Mat& src, const std::vector<double>& kernel)
{
    cv::Mat dst(src.size(), src.type());
    int kernelSize = kernel.size();
    int halfKernel = kernelSize / 2;

    for (int row = 0; row < src.rows; ++row) {
        for (int col = 0; col < src.cols; ++col) {
            if (src.channels() == 1) {
                double sum = 0.0;
                for (int k = 0; k < kernelSize; ++k) {
                    int c = col - halfKernel + k;
                    c = std::max(0, std::min(c, src.cols - 1));
                    sum += kernel[k] * src.at<uchar>(row, c);
                }
                dst.at<uchar>(row, col) = static_cast<uchar>(sum);
            } else if (src.channels() == 3) {
                cv::Vec3d sum(0, 0, 0);
                for (int k = 0; k < kernelSize; ++k) {
                    int c = col - halfKernel + k;
                    c = std::max(0, std::min(c, src.cols - 1));
                    cv::Vec3b pixel = src.at<cv::Vec3b>(row, c);
                    sum[0] += kernel[k] * pixel[0];
                    sum[1] += kernel[k] * pixel[1];
                    sum[2] += kernel[k] * pixel[2];
                }
                dst.at<cv::Vec3b>(row, col) = cv::Vec3b(
                    static_cast<uchar>(sum[0]),
                    static_cast<uchar>(sum[1]),
                    static_cast<uchar>(sum[2])
                );
            }
        }
    }

    return dst;
}

cv::Mat GaussianFilter::apply1DFilterCol(const cv::Mat& src, const std::vector<double>& kernel)
{
    cv::Mat dst(src.size(), src.type());
    int kernelSize = kernel.size();
    int halfKernel = kernelSize / 2;

    for (int row = 0; row < src.rows; ++row) {
        for (int col = 0; col < src.cols; ++col) {
            if (src.channels() == 1) {
                double sum = 0.0;
                for (int k = 0; k < kernelSize; ++k) {
                    int r = row - halfKernel + k;
                    r = std::max(0, std::min(r, src.rows - 1));
                    sum += kernel[k] * src.at<uchar>(r, col);
                }
                dst.at<uchar>(row, col) = static_cast<uchar>(sum);
            } else if (src.channels() == 3) {
                cv::Vec3d sum(0, 0, 0);
                for (int k = 0; k < kernelSize; ++k) {
                    int r = row - halfKernel + k;
                    r = std::max(0, std::min(r, src.rows - 1));
                    cv::Vec3b pixel = src.at<cv::Vec3b>(r, col);
                    sum[0] += kernel[k] * pixel[0];
                    sum[1] += kernel[k] * pixel[1];
                    sum[2] += kernel[k] * pixel[2];
                }
                dst.at<cv::Vec3b>(row, col) = cv::Vec3b(
                    static_cast<uchar>(sum[0]),
                    static_cast<uchar>(sum[1]),
                    static_cast<uchar>(sum[2])
                );
            }
        }
    }

    return dst;
}

cv::Mat GaussianFilter::apply2DFilter(const cv::Mat& src, const cv::Mat& kernel)
{
    cv::Mat dst(src.size(), src.type());
    int kernelSize = kernel.rows;
    int halfKernel = kernelSize / 2;

    for (int row = 0; row < src.rows; ++row) {
        for (int col = 0; col < src.cols; ++col) {
            if (src.channels() == 1) {
                double sum = 0.0;
                for (int i = 0; i < kernelSize; ++i) {
                    for (int j = 0; j < kernelSize; ++j) {
                        int r = row - halfKernel + i;
                        int c = col - halfKernel + j;
                        r = std::max(0, std::min(r, src.rows - 1));
                        c = std::max(0, std::min(c, src.cols - 1));
                        sum += kernel.at<double>(i, j) * src.at<uchar>(r, c);
                    }
                }
                dst.at<uchar>(row, col) = static_cast<uchar>(sum);
            } else if (src.channels() == 3) {
                cv::Vec3d sum(0, 0, 0);
                for (int i = 0; i < kernelSize; ++i) {
                    for (int j = 0; j < kernelSize; ++j) {
                        int r = row - halfKernel + i;
                        int c = col - halfKernel + j;
                        r = std::max(0, std::min(r, src.rows - 1));
                        c = std::max(0, std::min(c, src.cols - 1));
                        cv::Vec3b pixel = src.at<cv::Vec3b>(r, c);
                        double k = kernel.at<double>(i, j);
                        sum[0] += k * pixel[0];
                        sum[1] += k * pixel[1];
                        sum[2] += k * pixel[2];
                    }
                }
                dst.at<cv::Vec3b>(row, col) = cv::Vec3b(
                    static_cast<uchar>(sum[0]),
                    static_cast<uchar>(sum[1]),
                    static_cast<uchar>(sum[2])
                );
            }
        }
    }

    return dst;
}

cv::Mat GaussianFilter::apply2DGaussianFilter(const cv::Mat& src, int kernelSize, double sigma)
{
    if (kernelSize % 2 == 0) {
        kernelSize += 1;
    }

    cv::Mat kernel = create2DGaussianKernel(kernelSize, sigma);
    return apply2DFilter(src, kernel);
}

cv::Mat GaussianFilter::applySeparableGaussianFilter(const cv::Mat& src, int kernelSize, double sigma)
{
    if (kernelSize % 2 == 0) {
        kernelSize += 1;
    }

    std::vector<double> kernel = create1DGaussianKernel(kernelSize, sigma);
    cv::Mat rowFiltered = apply1DFilterRow(src, kernel);
    cv::Mat colFiltered = apply1DFilterCol(rowFiltered, kernel);
    return colFiltered;
}

cv::Mat GaussianFilter::computeDifference(const cv::Mat& img1, const cv::Mat& img2)
{
    if (img1.size() != img2.size() || img1.type() != img2.type()) {
        return cv::Mat();
    }

    cv::Mat diff;
    cv::absdiff(img1, img2, diff);

    if (diff.channels() == 3) {
        cv::cvtColor(diff, diff, cv::COLOR_BGR2GRAY);
    }

    double minVal, maxVal;
    cv::minMaxLoc(diff, &minVal, &maxVal);

    cv::Mat normalized;
    if (maxVal > 0) {
        diff.convertTo(normalized, CV_8U, 255.0 / maxVal);
    } else {
        normalized = diff.clone();
    }

    return normalized;
}
