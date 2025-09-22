#include <string>

struct LoadResult {
    bool success;
    std::string error;
    int width;
    int height;
    int channels;
};
