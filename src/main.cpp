#include "ImageSegmentation/ImageSegmentation.h"
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <image_path>" << std::endl;
        return 1;
    }

    try {
        // Create processor using factory
        auto processor = SegmentationFactory::createProcessor();
        
        // Load image
        auto load_result = processor->loadImage(argv[1]);
        if (!load_result.success) {
            std::cerr << "Failed to load image: " << load_result.error << std::endl;
            return 1;
        }
        
        std::cout << "Image loaded: " << load_result.width << "x" << load_result.height 
                  << " (" << load_result.channels << " channels)" << std::endl;
        
        // Perform segmentation
        auto seg_result = SegmentationFactory::performSegmentation(
            *processor, 
            SegmentationFactory::SegmentationType::KMEANS, 
            5
        );
        
        if (!seg_result.success) {
            std::cerr << "Segmentation failed: " << seg_result.error << std::endl;
            return 1;
        }
        
        std::cout << "Segmentation successful: " << seg_result.num_segments 
                  << " segments found" << std::endl;
        
        // Create modifier
        auto modifier = SegmentationFactory::createModifier(processor.get());
        auto load_segments_result = modifier->loadSegments();
        
        if (!load_segments_result.success) {
            std::cerr << "Failed to load segments: " << load_segments_result.error << std::endl;
            return 1;
        }
        
        // Modify first segment
        if (!load_segments_result.segment_ids.empty()) {
            int first_segment_id = load_segments_result.segment_ids[0];
            
            auto mod_result = modifier->adjustBrightness(first_segment_id, 1.5f);
            if (mod_result.success) {
                std::cout << "Brightness adjustment applied to segment " 
                          << first_segment_id << std::endl;
            }
            
            // Apply blur
            auto blur_result = modifier->applyBlur(first_segment_id, 7);
            if (blur_result.success) {
                std::cout << "Blur applied to segment " << first_segment_id << std::endl;
            }
        }
        
        std::cout << "Available segments: " << modifier->getAvailableSegmentCount() << std::endl;
        std::cout << "Modified segments: " << modifier->getModifiedSegmentCount() << std::endl;
        
        return 0;
        
    } catch (const ImageSegmentationException& e) {
        std::cerr << "Segmentation error: " << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}