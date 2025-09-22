struct Segment {
    int id;
    std::vector<uchar> image_buf;            // full segment PNG (may be empty if not provided)
    std::optional<std::vector<uchar>> mask_buf; // optional single-channel mask PNG
    std::optional<std::vector<uchar>> thumb_buf; // optional small thumbnail PNG
    std::optional<Rect> bbox;
    std::optional<float> confidence;
};