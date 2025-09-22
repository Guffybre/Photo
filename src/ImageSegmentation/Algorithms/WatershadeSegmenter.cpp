
// WatershedSegmenter implementation
SegmentationResult WatershedSegmenter::segment(const cv::Mat& image) {
    SegmentationResult result;
    
    if (image.empty()) {
        result.success = false;
        result.error = "No image provided";
        return result;
    }
    
    try {
        cv::Mat gray, thresh;
        cv::cvtColor(image, gray, cv::COLOR_RGB2GRAY);
        cv::threshold(gray, thresh, 0, 255, cv::THRESH_BINARY_INV + cv::THRESH_OTSU);
        
        // Noise removal
        cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3));
        cv::Mat opening;
        cv::morphologyEx(thresh, opening, cv::MORPH_OPEN, kernel, cv::Point(-1, -1), 2);
        
        // Sure background
        cv::Mat sure_bg;
        cv::dilate(opening, sure_bg, kernel, cv::Point(-1, -1), 3);
        
        // Sure foreground
        cv::Mat dist_transform, sure_fg;
        cv::distanceTransform(opening, dist_transform, cv::DIST_L2, 5);
        cv::threshold(dist_transform, sure_fg, 0.7 * 255, 255, 0);
        sure_fg.convertTo(sure_fg, CV_8U);
        
        // Unknown region
        cv::Mat unknown;
        cv::subtract(sure_bg, sure_fg, unknown);
        
        // Marker labeling
        cv::Mat markers;
        cv::connectedComponents(sure_fg, markers);
        markers += 1;
        markers.setTo(0, unknown == 255);
        
        // Apply watershed
        cv::Mat bgr_image;
        cv::cvtColor(image, bgr_image, cv::COLOR_RGB2BGR);
        cv::watershed(bgr_image, markers);
        
        // Create segmented image
        cv::Mat segmented = image.clone();
        segmented.setTo(cv::Scalar(255, 0, 0), markers == -1);
        
        // Extract unique markers and create segments
        std::vector<int> unique_markers;
        cv::Mat flat_markers = markers.reshape(1, markers.total());
        std::sort(flat_markers.begin<int>(), flat_markers.end<int>());
        auto last = std::unique(flat_markers.begin<int>(), flat_markers.end<int>());
        
        result.segments.clear();
        for (auto it = flat_markers.begin<int>(); it != last; ++it) {
            int marker = *it;
            if (marker > 1) { // Skip background and boundary
                cv::Mat mask = (markers == marker);
                cv::Mat segment = cv::Mat::zeros(image.size(), image.type());
                image.copyTo(segment, mask);
                
                std::string base64_segment = Base64Encoder::imageToBase64(segment);
                result.segments.emplace_back(marker, base64_segment);
            }
        }
        
        result.success = true;
        result.num_segments = result.segments.size();
        result.segmented_image_base64 = Base64Encoder::imageToBase64(segmented);
        
    } catch (const std::exception& e) {
        result.success = false;
        result.error = e.what();
    }
    
    return result;
}
