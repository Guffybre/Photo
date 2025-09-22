#include "OneFormerSegmenter.h"

OneFormerSegmenter::OneFormerSegmenter(const std::string& model_path) {
    // Load the model using OpenVINO™
    ov::Core core;
    model = core.read_model(model_path);
    OPENVINO_ASSERT(model->inputs().size() == 1, "Sample supports models with 1 input only");
    OPENVINO_ASSERT(model->outputs().size() == 1, "Sample supports models with 1 output only");
    std::string input_tensor_name = model->input().get_any_name();
    std::string output_tensor_name = model->output().get_any_name();
    compiled_model = core.compile_model(model, "AUTO:GPU,CPU");

}

SegmentationResult OneFormerSegmenter::segment(const cv::Mat& image) {
    SegmentationResult result;
    // Preprocess: resize to model input size (example: 224x224)
    cv::Mat resized;
    cv::resize(image, resized, cv::Size(224, 224));

    // Convert to float32 and normalize if needed
    resized.convertTo(resized, CV_32F, 1.0 / 255.0);

    cv::Mat chw;
    std::vector<cv::Mat> channels(3);
    cv::split(resized, channels);   // Split into BGR channels
    for (int i = 0; i < 3; ++i) {
        channels[i] = channels[i].reshape(1, 1); // Flatten HxW into one row
    }
    cv::hconcat(channels, chw);  // Concatenate to 1x(H*W*C)

    // Get pointer to data
    float* input_data = reinterpret_cast<float*>(chw.data);

    // Create OpenVINO tensor from memory buffer
    ov::Shape input_shape = {1, 3, 224, 224};  // NCHW format
    ov::element::Type input_type = ov::element::f32;

    ov::Tensor input_tensor(input_type, input_shape, input_data);
    ov::InferRequest request = compiled_model.create_infer_request();
    // Preprocess the image (resize, normalize, etc.)
    cv::Mat preprocessed_image = preprocess(image);

    // Create an OpenVINO™ tensor from the preprocessed image
    input_tensor = create_input_tensor(preprocessed_image);

    // Perform inference
    request.set_input_tensor(input_tensor);
    request.infer();

    // Postprocess the output to extract segmentation results
    result = postprocess(request.get_output_tensor());

    return result;
}

cv::Mat OneFormerSegmenter::preprocess(const cv::Mat& image) {
    // Implement preprocessing steps (resize, normalize, etc.)
}

ov::Tensor OneFormerSegmenter::create_input_tensor(const cv::Mat& image) {
    // Convert the preprocessed image to an OpenVINO™ tensor
}

SegmentationResult OneFormerSegmenter::postprocess(const ov::Tensor& output) {
    // Convert the output tensor to a SegmentationResult
}
