
struct ModificationResult {
    bool success;
    std::string error;
    std::string modified_image_base64;
    int segment_id;
    std::string modification_type;
};