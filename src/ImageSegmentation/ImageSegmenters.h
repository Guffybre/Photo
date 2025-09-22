#include "Algorithms/ISegmenter.h"
#include <vector>

class ImageSegmenters
{
public:
    std::vector<ISegmenter> getNNSegmenters() {return nnSegmenters;};
    std::vector<ISegmenter> getClassicSegmenters() {return classicsSegmenters;};
private:
    std::vector<ISegmenter> nnSegmenters;
    std::vector<ISegmenter> classicsSegmenters;
}; 