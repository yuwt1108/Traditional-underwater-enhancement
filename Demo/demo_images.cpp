#include "dehaze_common.h"
#include <opencv2/imgcodecs.hpp>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <vector>

namespace fs = std::filesystem;

#ifdef _WIN32
int wmain(int argc, wchar_t** argv)
#else
int main(int argc, char** argv)
#endif
try {
    if (argc != 3) {
        std::cerr << "Usage: demo_images input.jpg output.png\n";
        return 2;
    }
    const fs::path dest(argv[2]);
    if (dest.extension() != ".png" || fs::exists(dest))
        throw std::runtime_error("Choose a new .png output path");

    std::ifstream file(fs::path(argv[1]), std::ios::binary);
    if (!file) throw std::runtime_error("Cannot open input image");
    std::vector<unsigned char> bytes((std::istreambuf_iterator<char>(file)), {});
    if (bytes.empty()) throw std::runtime_error("Empty image");
    auto input = cv::imdecode(bytes, cv::IMREAD_COLOR);
    if (input.empty()) throw std::runtime_error("Cannot decode input image");

    Rank1PlusUnderwater processor;
    const auto result = processor.process(input, 1.0);
    if (!cv::imencode(".png", result, bytes))
        throw std::runtime_error("Cannot encode output image");
    std::ofstream out(dest, std::ios::binary);
    out.write(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    out.close();
    if (!out) throw std::runtime_error("Cannot save output image");
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
