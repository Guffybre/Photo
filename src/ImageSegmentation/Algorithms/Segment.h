#pragma once
#include <opencv2/opencv.hpp>
#include <optional>

struct Segment {
    int id = -1;                          // segment ID / label
    cv::Mat image;                         // full-size segment image (same type as original), may be empty
    cv::Mat mask;                          // single-channel mask CV_8U (0/255)
    cv::Mat thumbnail;                     // small preview image
    std::optional<cv::Rect> bbox;          // bounding box
    std::optional<float> confidence;       // optional confidence (useful for ML-based segmenters)
};