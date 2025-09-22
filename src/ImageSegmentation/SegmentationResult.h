// Result structures for clean API
struct SegmentationResult {
    bool success;
    std::string error;
    int num_segments;
    std::string segmented_image_base64;
    std::vector<std::pair<int, std::string>> segments; // id, base64_image
};
