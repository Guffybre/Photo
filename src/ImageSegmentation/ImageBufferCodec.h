#pragma once
#include <opencv2/opencv.hpp>
#include <vector>

class ImageBufferCodec {
public:
    static std::vector<uchar> imageToBuffer(const cv::Mat& image);
    static cv::Mat bufferToImage(const std::vector<uchar>& buffer);
};
