#include "KMeansSegmenter.h"
#include <opencv2/opencv.hpp>
#include <algorithm>

SegmentationResult KMeansSegmenter::segment(const cv::Mat& image) {
    SegmentationResult result;

    if (image.empty()) {
        result.success = false;
        result.error = "No image provided";
        return result;
    }

    // Convert grayscale to 3-channel if needed
    cv::Mat input;
    if (image.channels() == 1) {
        cv::cvtColor(image, input, cv::COLOR_GRAY2BGR);
    } else {
        input = image;
    }

    try {
        // Flatten image to Nx3 CV_32F for kmeans
        cv::Mat samples;
        input.convertTo(samples, CV_32F);
        samples = samples.reshape(1, input.rows * input.cols); // Nx3

        // Run KMeans
        cv::Mat labels, centers;
        const int attempts = 3;
        const cv::TermCriteria criteria(cv::TermCriteria::EPS + cv::TermCriteria::MAX_ITER, 10, 1.0);

        cv::kmeans(samples, k_clusters, labels, criteria, attempts, cv::KMEANS_RANDOM_CENTERS, centers);

        // Build colorized preview
        cv::Mat preview(input.size(), input.type());
        std::vector<cv::Vec3b> center_colors;
        center_colors.reserve(centers.rows);
        for (int i = 0; i < centers.rows; ++i) {
            uchar b = static_cast<uchar>(std::round(centers.at<float>(i, 0)));
            uchar g = static_cast<uchar>(std::round(centers.at<float>(i, 1)));
            uchar r = static_cast<uchar>(std::round(centers.at<float>(i, 2)));
            center_colors.emplace_back(b, g, r);
        }

        // Reshape labels to 2D
        cv::Mat label_map_2d = labels.reshape(1, input.rows); // CV_32S

        // Fill preview image
        for (int r = 0; r < label_map_2d.rows; ++r) {
            const int* lp = label_map_2d.ptr<int>(r);
            cv::Vec3b* dst = preview.ptr<cv::Vec3b>(r);
            for (int c = 0; c < label_map_2d.cols; ++c) {
                int lab = lp[c];
                if (lab < 0 || lab >= static_cast<int>(center_colors.size())) lab = 0;
                dst[c] = center_colors[lab];
            }
        }

        // Store preview and label map
        result.segmented_preview = preview;
        result.label_map = label_map_2d.clone();

        // Build per-segment images/masks/thumbnails
        storeSegmentedOutputs(result, input, result.label_map, preview, 8, 256);

        result.success = true;
        result.num_segments = static_cast<int>(result.segments.size());

    } catch (const std::exception& e) {
        result.success = false;
        result.error = e.what();
    }

    return result;
}

void KMeansSegmenter::storeSegmentedOutputs(
    SegmentationResult& out,
    const cv::Mat& original_image,
    const cv::Mat& label_map,
    const cv::Mat& segmented_preview,
    int maxIndividualSegments,
    int thumbMaxDim
) {
    out.segments.clear();

    // Determine number of labels
    double minVal, maxVal;
    cv::minMaxLoc(label_map, &minVal, &maxVal);
    int numLabels = static_cast<int>(maxVal) + 1;

    if (numLabels == 0) return;

    cv::Mat mask(label_map.size(), CV_8U);

    // If number of labels is small, create full per-segment images
    bool createFullImages = (numLabels <= maxIndividualSegments);

    for (int label = 0; label < numLabels; ++label) {
        // Build mask
        for (int r = 0; r < label_map.rows; ++r) {
            const int* src = label_map.ptr<int>(r);
            uchar* dst = mask.ptr<uchar>(r);
            for (int c = 0; c < label_map.cols; ++c) {
                dst[c] = (src[c] == label) ? 255 : 0;
            }
        }

        Segment s;
        s.id = label;
        s.mask = mask.clone();

        // Bounding box
        std::vector<cv::Point> pts;
        cv::findNonZero(s.mask, pts);
        if (!pts.empty()) s.bbox = cv::boundingRect(pts);

        // Full segment image
        if (createFullImages) {
            s.image = cv::Mat::zeros(original_image.size(), original_image.type());
            original_image.copyTo(s.image, s.mask);
        }

        // Thumbnail
        if (s.bbox) {
            cv::Mat roi = original_image(*s.bbox);
            double scale = 1.0;
            int w = roi.cols, h = roi.rows;
            int m = std::max(w, h);
            if (m > thumbMaxDim) scale = static_cast<double>(thumbMaxDim) / static_cast<double>(m);
            if (scale < 1.0) {
                cv::resize(roi, s.thumbnail, cv::Size(), scale, scale, cv::INTER_AREA);
            } else {
                s.thumbnail = roi.clone();
            }
        }

        out.segments.push_back(std::move(s));
    }

    out.label_map = label_map.clone();
    out.segmented_preview = segmented_preview.clone();
}
