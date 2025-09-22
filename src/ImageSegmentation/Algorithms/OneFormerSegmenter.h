#include "ISegmenter.h"
#include <openvino/openvino.hpp>
#include <opencv2/opencv.hpp>

class OneFormerSegmenter : public ISegmenter {
public:
    OneFormerSegmenter(const std::string& model_path);
    SegmentationResult segment(const cv::Mat& image) override;

private:
    std::shared_ptr<ov::Model> model;
    ov::CompiledModel compiled_model;
    cv::Mat preprocess(const cv::Mat& image);
    ov::Tensor create_input_tensor(const cv::Mat& image);
    SegmentationResult postprocess(const ov::Tensor& output);

};
