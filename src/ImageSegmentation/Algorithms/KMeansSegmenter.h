#pragma once
#include "ISegmenter.h"

class KMeansSegmenter : public ISegmenter {
public:
    explicit KMeansSegmenter(int k = 4) : k_clusters(k) {}
    SegmentationResult segment(const cv::Mat& image) override;
    void setNumClusters(int k) override { k_clusters = k; }

private:
    int k_clusters;

    // helper to store per-segment images/masks
    void storeSegmentedOutputs(
        SegmentationResult& out,
        const cv::Mat& original_image,
        const cv::Mat& label_map,
        const cv::Mat& segmented_preview,
        int maxIndividualSegments = 8,
        int thumbMaxDim = 256
    );
};
