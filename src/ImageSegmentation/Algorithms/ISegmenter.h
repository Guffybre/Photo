#pragma once
#include "SegmentationResult.h"
#include <opencv2/opencv.hpp>

class ISegmenter {
public:
    virtual ~ISegmenter() = default;

    // Segment an image and return a SegmentationResult
    virtual SegmentationResult segment(const cv::Mat& image) = 0;

    // Optional: configure number of clusters / model parameters
    virtual void setNumClusters(int k) { (void)k; }
};
