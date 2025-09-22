#pragma once
#include "Segment.h"
#include <vector>
#include <string>

struct SegmentationResult {
    bool success = false;
    std::string error;

    int num_segments = 0;

    cv::Mat segmented_preview;             // colorized preview of segmentation
    cv::Mat label_map;                      // single-channel label map (CV_32S)

    std::vector<Segment> segments;         // individual segment data

    bool empty() const { return !success; }
};