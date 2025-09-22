#include "ImageBufferCodec.h"

std::vector<uchar> ImageBufferCodec::imageToBuffer(const cv::Mat& image) {
    if (image.empty()) {
        throw std::invalid_argument("Empty image cannot be encoded");
    }

    cv::Mat bgr_image;
    if (image.channels() == 3) {
        cv::cvtColor(image, bgr_image, cv::COLOR_RGB2BGR);
    } else {
        bgr_image = image;
    }

    std::vector<uchar> buffer;
    std::vector<int> params = {cv::IMWRITE_PNG_COMPRESSION, 3};  

    if (!cv::imencode(".png", bgr_image, buffer, params)) {
        throw std::runtime_error("Failed to encode image to PNG buffer");
    }

    return buffer;
}

cv::Mat ImageBufferCodec::bufferToImage(const std::vector<uchar>& buffer) {
    if (buffer.empty()) {
        throw std::invalid_argument("Empty buffer cannot be decoded");
    }

    cv::Mat image = cv::imdecode(buffer, cv::IMREAD_COLOR);
    if (image.empty()) {
        throw std::runtime_error("Failed to decode image buffer");
    }

    cv::cvtColor(image, image, cv::COLOR_BGR2RGB);
    return image;
}
